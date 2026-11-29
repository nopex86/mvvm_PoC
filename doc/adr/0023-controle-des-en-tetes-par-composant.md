# ADR-0023 — Contrôle des en-têtes publics par composant (modèle « headersclean » de Qt)

- **Statut :** Acceptée
- **Date :** 2026-11-29

## Contexte
ADR-0021 a retiré la vérification de CMake (`VERIFY_INTERFACE_HEADER_SETS`), dont les chemins dépassaient 260 caractères. Deux manques en découlaient :
- plus rien ne compilait un en-tête public qu'aucun `.cpp` n'inclut encore ; or la conception se fait d'abord par les en-têtes d'un composant, avant ses `.cpp` ;
- clang-uml ne lisant que des `.cpp`, un composant d'en-têtes était lu à travers tous les `.cpp` du projet (environ 80 s par composant), et un composant tout neuf n'avait pas de diagramme.

## Décision
- Fonction `add_component_header_check(<composant>)` (`cmake/ComponentHeaders.cmake`), appelée dans le `CMakeLists.txt` de chaque composant : elle génère `<build>/components/<composant>/headers.cpp`, qui inclut tous les en-têtes publics du composant (son `FILE_SET HEADERS`), et le compile dans la cible `<composant>_headers` (bibliothèque OBJECT jamais liée) **dans le build normal**. C'est le principe du test « headersclean » de Qt.
- `add_component_docs` lit ce fichier : seul pour un composant d'en-têtes, avec les `.cpp` du composant sinon. Le diagramme `velaryon_packages` le lit aussi.

## Alternatives écartées
- Un fichier par en-tête (`VERIFY_INTERFACE_HEADER_SETS`, Bazel `parse_headers`, tests `test/headers` de Boost) : plus strict, mais chemins trop longs dans le dossier du projet (ADR-0021).
- Choisir à la main, pour chaque composant d'en-têtes, un `.cpp` qui l'utilise : rapide, mais une liste à maintenir et rien pour un composant neuf.
- Doxygen, qui lit les en-têtes directement : pas de séparation dépendances / ownership, pas de PlantUML.

## Conséquences et compromis
- Un en-tête public qui ne compile pas casse le build normal, même avant tout `.cpp`.
- Les en-têtes d'un composant sont compilés ensemble, pas chacun seul : un include oublié peut être masqué par l'en-tête inclus juste avant. La règle « chaque `.cpp` inclut son propre en-tête en premier » reste nécessaire.
- Le diagramme d'un composant existe dès que ses en-têtes existent ; un composant d'en-têtes se génère en quelques secondes (`core` : 2 s au lieu de 83 s) et ne montre plus que ses propres types (les spécialisations de modèles venues du reste du projet disparaissent).
- Douze cibles `<composant>_headers` de plus, compilées à chaque build complet (une petite unité de compilation chacune).
- Ajouter un composant : deux lignes, `add_component_header_check(<composant>)` puis `add_component_docs(<composant>)`.
- Remplace en partie ADR-0021 (contrôle des en-têtes) et ADR-0022 (lecture des composants d'en-têtes à travers tout le projet).
