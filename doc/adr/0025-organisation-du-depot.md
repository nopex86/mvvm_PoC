# ADR-0025 — Organisation du dépôt, emplacement des ADR et synchronisation du C3

- **Statut :** Acceptée, remplacée en partie par ADR-0027, ADR-0031 et ADR-0032
- **Date :** 2026-11-29

## Contexte
ADR-0020 avait archivé `doc/` et sorti les ADR dans un dossier `adr/` à la racine. L'organisation a été revue : les anciens diagrammes, la maquette et les notes de travail n'ont pas à être versionnés, et `doc/` redevient le dossier de la documentation vivante. Chaque déplacement obligeait à corriger les chemins écrits dans les ADR et les consignes. Par ailleurs, le C3 fait main n'avait pas de moyen simple de savoir s'il était encore à jour par rapport au C3 généré.

## Décision
- **Racine** : `apps/`, `components/`, `cmake/`, `doc/`, `doc-gen/`, `CMakeLists.txt`, `CMakePresets.json`, `README.md`, `.gitignore`.
- **`doc/`** : documentation vivante, faite main.
  - `doc/adr/` : les ADR et leur index ;
  - `doc/architecture/` : le C3 fait main, source (`c3_components.puml`) et image.
- **`.aisource/`** : sources de travail locales (anciens diagrammes, maquette PySide6, notes, exemples pour l'IA), **non versionnées** (`.gitignore`). Ce n'est pas une référence du projet.
- **`README.md` à la racine** : seul endroit qui donne la structure du dépôt et les emplacements (dont celui des ADR), les règles des composants et les commandes. Il reprend les règles de l'ancien `consignes_prog.md`.
- **Les ADR ne mentionnent pas leur propre emplacement** (« rangé avec les autres ADR », « le `README.md` du dossier des ADR ») ; les consignes du workflow renvoient au `README.md` du projet pour les chemins.
- **Synchronisation du C3** : le C3 fait main porte une date de synchronisation (`caption` du diagramme). Le C3 généré de référence est `doc-gen/cmake/targets_reduced.dot`, versionné et déterministe. Il est désynchronisé si ce fichier a changé après cette date : `git log -1 --format=%cs -- doc-gen/cmake/targets_reduced.dot` donne la date de son dernier changement, et `git diff` le montre au moment du commit.

## Alternatives écartées
- Garder les ADR dans `adr/` à la racine : un dossier de plus à la racine, séparé du reste de la documentation.
- Mettre une date de génération dans le graphe généré : elle change à chaque génération, même sans changement de structure, et rendrait `git diff` inutilisable pour repérer une vraie évolution.
- Comparer automatiquement les deux C3 : demanderait un script de comparaison, à maintenir (ADR-0020).

## Conséquences et compromis
- `.aisource/` n'existe que sur le poste qui l'a créé : un autre développeur, ou une intégration continue, n'y a pas accès. Rien de nécessaire à la compilation ni aux règles du projet ne doit s'y trouver.
- Les outils de recherche qui respectent `.gitignore` (ripgrep, et la recherche de nombreux éditeurs et agents) ignorent `.aisource/` par défaut : il faut le leur désigner explicitement.
- Déplacer `doc/adr/` ne demande plus qu'une mise à jour du `README.md` à la racine.
- La détection de désynchronisation du C3 reste manuelle (comparer deux dates, ou regarder le `git diff`), mais ne coûte aucun outil.
- Remplace en partie ADR-0020 (archivage de `doc/`, ADR dans `adr/` à la racine).
