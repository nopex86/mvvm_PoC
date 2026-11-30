# Velaryon — PoC MVVM C++20 / Qt 6

Preuve de concept de l'IHM opérateur d'un banc d'essai de moteur-fusée à ergols liquides : un plan d'afficheurs éditable (vannes, palette, fenêtre de logique par afficheur), alimenté par un banc simulé. Architecture MVVM découpée en composants CMake.

Site du projet : <https://nopex86.github.io/mvvm_PoC/> (référence de l'API Doxygen dans `/api/`).

## Structure du dépôt

```
.
├── .github/workflows/docs.yml  Génère le site (Sphinx + Doxygen) et le publie sur GitHub Pages
├── CMakeLists.txt            Liste des composants, options, cible docs
├── CMakePresets.json         Presets de configuration, de build et de génération de la doc
├── README.md                 Ce fichier : structure, règles, commandes
├── apps/
│   └── velaryon/             Application opérateur : main.cpp = racine de composition
├── cmake/                    Fonctions CMake communes
│   ├── VelaryonDemo.cmake      velaryon_add_demo : exécutable de démo d'un composant d'IHM
│   ├── ComponentHeaders.cmake  add_component_header_check : en-têtes publics compilés
│   └── ComponentDocs.cmake     add_component_docs : diagrammes générés du composant
├── components/               Un dossier par composant (voir ci-dessous)
├── doc/                      Documentation faite main et source du site Sphinx
│   ├── conf.py               Configuration Sphinx
│   ├── requirements.txt      Paquets Python du site (installés sur la VM GitHub)
│   ├── index.rst             Page d'accueil du site
│   ├── poc/                  Partie « Le PoC » (questions, limites)
│   ├── architecture/         Partie « L'architecture » et C3 fait main (c3_*.puml, c3_composants.iuml),
│   │   └── composants/         synchronisé avec le C3 généré ; une page par composant
│   ├── methode/              Partie « La méthode » (outils, C4, retour d'expérience, maquette)
│   ├── decisions.rst         Sommaire des ADR dans le site
│   ├── adr/                  Décisions d'architecture, en Markdown (index : README.md du dossier)
│   ├── Doxyfile              Configuration Doxygen (référence de l'API, /api/ du site)
│   └── api-mainpage.md       Page d'accueil du site Doxygen
└── doc-gen/                  Documentation générée depuis le code (ne pas éditer)
    ├── clang-uml.yml.in        Configuration clang-uml (modèles de diagramme par composant)
    ├── CMakeGraphVizOptions.cmake  Options du graphe des cibles CMake
    ├── clang-uml/              <composant>.puml, <composant>_ownership.puml, velaryon_packages.puml
    └── cmake/                  targets.dot (C3 généré, toutes les dépendances déclarées)
```

Non versionnés (voir `.gitignore`) : `build/` (dossiers de build des presets, site généré), `.cache/` (index clangd), `.aisource/` (sources de travail locales : anciens diagrammes, maquette PySide6, notes), et les PNG des diagrammes produits en local (le site les dessine en SVG à partir des sources).

### Composants

```
components/
├── core/                            Result, RingBuffer (C++ standard)
├── data_interface/                  Interfaces des canaux d'état et de télémétrie
├── data_simulation/                 Banc simulé (émetteurs, scénario d'essai)
├── data_reader_interface/           Capacités de paramétrage d'un afficheur
├── logic_widget_interface/          Marqueur d'afficheur paramétrable (ILogicWidget)
├── view_model_provider_interface/   Vue exposant son View-Model
├── plan_widget_interface/           Écrire un afficheur posable sur le plan
├── plan_widget_registry_interface/  Registre des afficheurs (lecture / écriture)
├── widget_logic_dialog/             Cadre de la fenêtre de logique et page_interface
├── logic_pages/                     Pages State / Telemetry / Command / Display State
├── plan_window/                     Plan, overlay d'édition, palette, registre
└── valve_control_widget/            Afficheur de contrôle de vanne
```

Organisation d'un composant :

```
components/<composant>/
├── CMakeLists.txt                       Cible velaryon_<composant> (alias velaryon::<composant>)
├── include/velaryon/<composant>/...     En-têtes publics (miroir du namespace velaryon::<composant>::...)
├── src/                                 Implémentation et en-têtes privés (absent pour un composant d'en-têtes)
├── tests/                               Tests (composants métier)
└── demo/                                Démo (composants d'IHM)
```

## Règles

- Un composant = une cible CMake `velaryon_<composant>` (alias `velaryon::<composant>`), INTERFACE s'il n'a que des en-têtes, STATIC sinon ; namespace `velaryon::<composant>` (ADR-0016, ADR-0017).
- Dépendances déclarées dans le `CMakeLists.txt` du composant : `PUBLIC` si le type apparaît dans un en-tête public, `PRIVATE` sinon, `INTERFACE` pour un composant d'en-têtes. Pas de cycle ; les composants d'interface ne dépendent que de composants d'interface.
- Seule la racine de composition (`apps/velaryon/main.cpp`) choisit les implémentations concrètes ; les composants concrets exposent une façade d'assemblage (ADR-0018).
- Chaque `.cpp` inclut son propre en-tête en premier (ADR-0021).
- Initialisation par accolades (`T x{...}`, `: m_x{...}`), sauf pour un type à constructeur `std::initializer_list` dont le sens changerait (ADR-0029).
- Types écrits plutôt qu'`auto` (boucles `for` comprises), sauf lambda, liaison structurée, retour dépendant d'un template, type déjà écrit sur la ligne (`make_unique<T>`, casts) et itérateurs (ADR-0033).
- Ajouter un composant :
  1. créer `components/<composant>/` selon l'organisation ci-dessus ;
  2. l'ajouter à `VELARYON_COMPONENTS` dans le `CMakeLists.txt` principal (après ses dépendances) ;
  3. terminer son `CMakeLists.txt` par `add_component_header_check(<composant>)` puis `add_component_docs(<composant>)` ;
  4. pour un composant d'IHM, ajouter une démo avec `velaryon_add_demo` ;
  5. créer sa page `doc/architecture/composants/<composant>.rst` (rôle, diagrammes de `doc-gen/`).
- Toute décision d'architecture ou de conception est consignée dans un ADR (`doc/adr/`).
- Documentation : les pages sont en reStructuredText, les ADR en Markdown. Un diagramme est versionné sous forme de source (`.puml`, `.dot`) et dessiné en SVG par le site ; les croquis et captures d'écran sont des PNG (ADR-0027). Un extrait de code est inclus par `literalinclude`, repéré par des lignes existantes du code (`:start-at:` / `:end-before:`) : renommer une fonction citée fait échouer la construction du site (ADR-0030).

## Commandes

Windows (Qt 6.10.1 MinGW dans `C:/Qt`) ; sur macOS, remplacer `windows-qt-mingw` par `macos-qt` et `docs-windows` par `docs-macos`.

```powershell
cmake --preset windows-qt-mingw                 # configuration
cmake --build --preset windows-qt-mingw         # build : application, composants, tests, démos
ctest --test-dir build/windows-qt-mingw         # tests
cmake --build --preset windows-qt-mingw --target docs_<composant>   # diagrammes d'un composant
cmake --build --preset docs-windows             # toute la doc générée (environ 10 min)
```

Exécutables produits dans `build/<preset>/` : `VelaryonV3` (application), `plan_window_demo`, `widget_logic_dialog_demo`, `logic_pages_demo`, `valve_control_widget_demo`.

Options CMake : `VELARYON_BUILD_DEMOS` (ON), `VELARYON_STRICT_WARNINGS` (ON), `VELARYON_WARNINGS_AS_ERRORS` (OFF), `BUILD_TESTING` (ON).

Outils de la doc générée : clang-uml, Java + plantuml.jar, Graphviz (`dot`).

## Documentation

- **Référence : le code** et ses diagrammes générés dans `doc-gen/` (ADR-0020, ADR-0022) : à régénérer après toute modification de code et à commiter (seules les sources `.puml` / `.dot` sont versionnées, ADR-0027).
- **C3 fait main** : `doc/architecture/c3_dependances.puml` et `c3_transverses.puml` (parties communes : `c3_composants.iuml`, `c3_legende.iuml`), à garder synchronisé avec le C3 généré (`doc-gen/cmake/targets.dot`) ; voir ADR-0025, ADR-0031 et ADR-0032.
- **Décisions** : `doc/adr/` (index : `doc/adr/README.md`).
- **Site** : généré et publié par GitHub Actions à chaque push sur `main` (ADR-0026, ADR-0027), diagrammes compris ; rien à installer en local. Les avertissements de Sphinx apparaissent en annotations du run. Pour voir la référence de l'API en local : `doxygen doc/Doxyfile` depuis la racine, puis ouvrir `build/doxygen/api/index.html`.
