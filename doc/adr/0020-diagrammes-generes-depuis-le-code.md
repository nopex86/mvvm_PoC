# ADR-0020 — Diagrammes générés depuis le code, doc/ archivé, pas de scripts maison

- **Statut :** Acceptée, remplacée en partie par ADR-0021, ADR-0025 et ADR-0027
- **Date :** 2026-11-28

## Contexte
Le découpage en composants (ADR-0016, ADR-0017) avait pour but de pouvoir se baser sur le code lui-même : une fois chaque composant isolé dans sa cible et son namespace, ses diagrammes peuvent être produits automatiquement. Les diagrammes faits main de `doc/` divergent du code à chaque refonte. Par ailleurs, les garde-fous écrits en scripts CMake (ADR-0019) sont du code maison que l'équipe ne souhaite pas maintenir.

## Décision
- **`doc/` est archivé** : plus aucune modification. Les ADR en sortent et vivent dans `adr/` à la racine (numérotation continue).
- **La référence est le code**, et ses diagrammes générés dans `doc-gen/` par la cible `docs` (presets de build `docs-windows` / `docs-macos`), à la demande :
  - par composant, `doc-gen/clang-uml/<composant>.puml` (classes avec membres, héritage, dépendances d'usage, et les types des autres composants directement liés) et `<composant>_ownership.puml` (composition, agrégation, association ; `QPointer` traité comme une association) ;
  - `doc-gen/clang-uml/velaryon_packages.puml` : dépendances entre namespaces ;
  - `doc-gen/cmake/targets.png` : graphe des cibles CMake réduit aux composants et à l'application (C3 généré) ;
  - PNG produits par PlantUML pour chaque `.puml`.
- La configuration clang-uml est un modèle (`doc-gen/clang-uml.yml.in`) rempli par `configure_file` avec les chemins du projet et du build courant. Les composants d'en-têtes, sans `.cpp`, sont lus à travers tous les `.cpp` du projet (seul leur namespace est gardé) ; un en-tête qu'aucun `.cpp` n'inclut n'apparaît pas.
- **Plus de scripts maison** : suppression de `cmake/VelaryonArchitecture.cmake` (règles de dépendance à la configuration), `cmake/check_includes.cmake` (test `architecture.includes`) et `doc-gen/strip_qt_meta.cmake` (nettoyage des méthodes Qt).
- Conservés, car sans script : la fonction `velaryon_add_demo` (`cmake/VelaryonDemo.cmake`), le test `architecture.headers` (fonction intégrée `VERIFY_INTERFACE_HEADER_SETS`), les warnings stricts (désormais `add_compile_options` dans le CMake principal).

## Alternatives écartées
- Migrer `doc/src/` vers `doc/components/` et le tenir à jour à la main : double saisie, divergence inévitable.
- Garder `strip_qt_meta.cmake` : diagrammes plus propres, mais un script à maintenir.
- Écrire `doc-gen/clang-uml.yml` avec des chemins de build en dur : casse dès qu'on change de preset ou de machine.
- Créer un dossier `adr/` neuf en laissant les anciens ADR dans `doc/` : historique coupé en deux.

## Conséquences et compromis
- Les règles d'ADR-0019 ne sont plus vérifiées automatiquement : cycles, composant d'en-têtes vers composant compilé, dépendance vers `data_simulation`, include d'une dépendance seulement transitive. CMake n'en vérifie aucune ; elles se contrôlent à l'œil sur le graphe généré et en revue. Remplace en partie ADR-0019.
- Chaque classe `Q_OBJECT` affiche les méthodes ajoutées par Qt (`metaObject`, `qt_metacast`, `qt_metacall`, `tr`, `staticMetaObject`) : clang-uml ne filtre pas une méthode par son nom.
- La génération prend plusieurs minutes ; elle reste hors du build normal.
- La conception ne précède plus le code sous forme de diagramme fait main : on la discute (et on la consigne en ADR), on code, puis on régénère.
- La configuration clang-uml énumère les composants : un nouveau composant y ajoute ses deux diagrammes (comme il s'ajoute à `VELARYON_COMPONENTS`).
