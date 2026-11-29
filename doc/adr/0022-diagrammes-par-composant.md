# ADR-0022 — Diagrammes générés par composant, à partir de modèles

- **Statut :** Acceptée, remplacée en partie par ADR-0023
- **Date :** 2026-11-28

## Contexte
ADR-0020 génère tous les diagrammes en une seule fois (cible `docs`), à partir d'une configuration clang-uml qui liste les 12 composants à la main (environ 700 lignes). Or chaque diagramme ne concerne qu'un composant : régénérer tout pour en voir un seul coûte plusieurs minutes, et chaque nouveau composant oblige à recopier deux blocs de configuration.

## Décision
- `doc-gen/clang-uml.yml.in` définit deux **modèles de diagramme** clang-uml (`diagram_templates`), paramétrés par le composant (`component`) et les fichiers à lire (`glob`) :
  - `component_classes` → `<composant>.puml` ;
  - `component_ownership` → `<composant>_ownership.puml`.
  Il ne garde qu'un diagramme global, `velaryon_packages`. Il fait environ 90 lignes et ne cite plus aucun composant.
- Chaque composant déclare sa cible de diagrammes dans son `CMakeLists.txt` avec une ligne `add_component_docs(<composant>)` (fonction de `cmake/ComponentDocs.cmake`). La cible `docs_<composant>` génère ses diagrammes et leurs PNG, à la demande.
- Un composant d'en-têtes (sans `src/` : interfaces, structures de paramètres) n'a que le diagramme de classes : son diagramme d'ownership était toujours vide (0 relation pour les 7), et il coûtait une lecture complète du projet.
- La cible `docs` (presets `docs-windows` / `docs-macos`) lance toutes les cibles `docs_<composant>`, puis le graphe CMake et `velaryon_packages`.
- Les générations passent l'une après l'autre (pool Ninja `component_docs` de taille 1) : un clang-uml peut prendre près de 2 Go de mémoire.

## Alternatives écartées
- Garder la liste complète et sélectionner les diagrammes avec `clang-uml -n` : cible par composant possible, mais configuration toujours longue et à compléter à chaque composant.
- Un seul modèle produisant les deux diagrammes : clang-uml ne génère qu'un diagramme par appel de modèle.
- Un fichier de configuration clang-uml par composant : réglages globaux recopiés douze fois.

## Conséquences et compromis
- Un composant se régénère seul (par exemple `plan_window` en environ 80 s) ; un composant d'en-têtes reste plus lent, car il est lu à travers tous les `.cpp` du projet (clang-uml analyse chaque `.cpp` avec Clang, en-têtes Qt compris, sans cache).
- Générer tout prend nettement plus longtemps qu'une configuration unique (environ 40 min avec les deux diagrammes partout, moins sans les diagrammes d'ownership vides) : chaque diagramme relit ses `.cpp` depuis zéro.
- Si un composant d'en-têtes se met un jour à posséder quelque chose (une structure contenant une autre), son ownership ne sera pas dessiné.
- Ajouter un composant : une ligne `add_component_docs(<composant>)`, plus rien dans la configuration clang-uml.
- Douze cibles `docs_<composant>` de plus dans la liste des cibles de l'IDE.
- La cible `docs` ne vide plus `doc-gen/clang-uml/` : les diagrammes d'un composant supprimé ou renommé restent jusqu'à ce qu'on les efface à la main. Régénérer un seul composant laisse les autres diagrammes tels quels, éventuellement en retard sur le code.
- Les variables passées au modèle sont insérées telles quelles dans le YAML : un chemin de projet contenant une virgule ou commençant par `*` casserait la configuration.
