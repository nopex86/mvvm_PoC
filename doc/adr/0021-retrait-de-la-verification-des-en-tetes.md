# ADR-0021 — Retrait de la vérification automatique des en-têtes

- **Statut :** Acceptée, remplacée en partie par ADR-0023
- **Date :** 2026-11-28

## Contexte
ADR-0019 avait activé `CMAKE_VERIFY_INTERFACE_HEADER_SETS` et le test `architecture.headers` : CMake génère un petit fichier `.cxx` par en-tête public (une seule ligne `#include` de l'en-tête) et le compile, pour vérifier que chaque en-tête est autonome.
Dans le dossier de build du projet, les chemins de ces fichiers dépassent la limite de 260 caractères de Windows (jusqu'à 278), par exemple :
`C:/Users/pduha/Documents/projets-codes/Project-study/poc-1-mvvm-demo/build/windows-qt-mingw/components/plan_widget_registry_interface/velaryon_plan_widget_registry_interface_verify_interface_header_sets/velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistrar.hpp.cxx`.
Conséquences : 11 warnings CMake à chaque configuration et échec du test sous `ctest` (le build normal n'était pas touché). Raccourcir le nom du dossier de build ne suffit pas.

## Décision
- Retrait de `set(CMAKE_VERIFY_INTERFACE_HEADER_SETS ON)` et du test `architecture.headers`.
- Règle de programmation à la place : chaque `.cpp` inclut son propre en-tête en **premier** ; un en-tête sans `.cpp` (interface, en-tête seul) inclut lui-même tout ce qu'il utilise et se relit avec cette exigence. Tous les `.cpp` des composants la respectent déjà.

## Alternatives écartées
- Option désactivée par défaut, à activer depuis un dossier de build à chemin court : garde la vérification, mais un réglage de plus à connaître et rarement utilisé.
- Déplacer le projet dans un dossier moins profond, ou activer les chemins longs de Windows : réglage machine, non garanti avec MinGW et Ninja.
- Raccourcir les noms de composants : moins lisibles, pour un gain qui ne suffit pas à lui seul.

## Conséquences et compromis
- Plus aucune vérification automatique qu'un en-tête public est autonome : un include manquant n'apparaît que lorsque quelqu'un inclut l'en-tête seul ou en premier.
- La règle « propre en-tête en premier » couvre automatiquement les en-têtes qui ont un `.cpp` (la première ligne du `.cpp` joue le rôle du test) ; les en-têtes seuls (composants d'interface, gabarits) ne sont vérifiés qu'en relecture.
- Plus de warnings CMake sur les chemins longs ; `ctest` passe dans le dossier de build du preset.
- Remplace en partie ADR-0019 et ADR-0020 (qui gardait `architecture.headers`).
