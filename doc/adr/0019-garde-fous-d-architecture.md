# ADR-0019 — Garde-fous d'architecture et démos des composants d'IHM

- **Statut :** Acceptée, remplacée en partie par ADR-0020 et ADR-0021
- **Date :** 2026-11-28

## Contexte
Le découpage en composants (ADR-0016) ne tient que si ses règles sont vérifiées automatiquement : sinon une dépendance de trop, un cycle ou un include « qui passe par hasard » (dépendance seulement transitive) s'installent sans bruit. CMake n'en vérifie aucune (il accepte même les cycles entre bibliothèques statiques). Par ailleurs, chaque composant d'IHM doit pouvoir être essayé seul.

## Décision
- **Liste unique des composants** (`VELARYON_COMPONENTS`, CMake principal), parcourue par les contrôles.
- **Contrôles à la configuration** (`cmake/VelaryonArchitecture.cmake`, erreur bloquante) sur les dépendances déclarées :
  1. pas de cycle entre composants ;
  2. un composant d'en-têtes (INTERFACE) ne dépend que de composants d'en-têtes (le stable est abstrait) ;
  3. aucun composant ne dépend de `data_simulation` (réservé aux applications et aux démos) ;
  4. un composant ne dépend que de composants connus (ni application ni démo).
- **Tests ctest :**
  - `architecture.includes` (`cmake/check_includes.cmake`) : pour chaque cible (composants, tests, démos, application), chaque `#include "velaryon/<x>/..."` vise le composant de la cible ou une **dépendance directe** déclarée ;
  - `architecture.headers` : chaque en-tête public compile seul (`CMAKE_VERIFY_INTERFACE_HEADER_SETS`).
- **Warnings stricts** par défaut (`VELARYON_STRICT_WARNINGS` : `-Wall -Wextra -Wpedantic`, `/W4`) ; `-Werror` / `/WX` en option (`VELARYON_WARNINGS_AS_ERRORS`, OFF).
- **Démos** (`VELARYON_BUILD_DEMOS`, ON) via `velaryon_add_demo()` (`cmake/VelaryonDemo.cmake`), une par composant d'IHM, dans `components/<composant>/demo/` : `plan_window_demo`, `widget_logic_dialog_demo`, `logic_pages_demo`, `valve_control_widget_demo`. Exécutables à la racine du dossier de build (DLL Qt partagées) ; les windeployqt sont sérialisés (pool Ninja `velaryon_qt_deploy`).
- **Tests métier** : inchangés (`core`, `data_simulation`) ; les composants d'interface n'ont pas de logique. Les tests de View-Models d'IHM (QtTest hors écran) sont reportés.

## Outils de référence et alternatives écartées
- Le contrôle des includes est l'équivalent maison de `gn check` (GN : Chromium, Fuchsia), de `layering_check` (Bazel, sous clang) et de `checkdeps` (script Python de Chromium, règles dans des fichiers `DEPS`).
- Les règles de couches et de cycles sont le terrain d'outils dédiés, souvent commerciaux : Axivion, Sonargraph, Lattix, CppDepend.
- Écartés : changer de système de build (Bazel, GN) ; `layering_check` (indisponible avec GCC/MinGW) ; outils commerciaux (disproportionnés pour un PoC).
- Piste ultérieure, complémentaire : include-what-you-use (chaque fichier inclut ce qu'il utilise, sans notion d'architecture).
- Tableau de niveaux (couches numérotées) : écarté, à maintenir à la main ; les quatre règles couvrent l'essentiel.

## Conséquences et compromis
- Une règle violée bloque la configuration : il faut corriger avant de pouvoir compiler (voulu, mais contraignant pendant une refonte).
- `architecture.includes` lit les fichiers par expression régulière, sans préprocesseur : les includes produits par macro ou conditionnels ne sont pas distingués. C'est du code maison, à maintenir ; s'il devient gênant, il peut être retiré sans toucher au reste (supprimer l'appel `add_test`).
- `architecture.headers` recompile tous les en-têtes publics (environ 30 s) ; les démos allongent le build complet. Les deux se désactivent (options, `ctest -E architecture.headers`).
- Vérifié en provoquant chaque garde-fou sur une copie du projet : cycle, composant d'en-têtes vers composant compilé, dépendance vers `data_simulation`, include d'une dépendance seulement transitive, en-tête public non autonome.
