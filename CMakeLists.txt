cmake_minimum_required(VERSION 3.23)  # FILE_SET HEADERS (ADR-0016)

project(VelaryonV3 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Sur macOS, un bundle .app place l'exécutable dans VelaryonV3.app/Contents/MacOS/ :
# le lancer depuis l'IDE ou en ligne de commande via build/VelaryonV3 échoue alors.
# Par défaut on produit donc un exécutable simple ; activer l'option pour packager.
option(VELARYON_MACOS_BUNDLE "Construire un bundle .app sur macOS" OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Threads REQUIRED)

# Tests des composants métier : ctest --preset ou ctest dans le dossier de build.
option(BUILD_TESTING "Construire les tests des composants" ON)
if(BUILD_TESTING)
    enable_testing()
endif()

option(VELARYON_BUILD_DEMOS "Construire les démos des composants d'IHM" ON)
option(VELARYON_STRICT_WARNINGS "Warnings stricts (-Wall -Wextra -Wpedantic, /W4)" ON)
option(VELARYON_WARNINGS_AS_ERRORS "Warnings traités comme des erreurs" OFF)
include(cmake/VelaryonDemo.cmake)
include(cmake/ComponentHeaders.cmake)
include(cmake/ComponentDocs.cmake)

# Warnings stricts sur toutes les cibles du projet (ADR-0020).
if(VELARYON_STRICT_WARNINGS)
    if(MSVC)
        add_compile_options(/W4 $<$<BOOL:${VELARYON_WARNINGS_AS_ERRORS}>:/WX>)
    else()
        add_compile_options(-Wall -Wextra -Wpedantic $<$<BOOL:${VELARYON_WARNINGS_AS_ERRORS}>:-Werror>)
    endif()
endif()

# ---------------------------------------------------------------------------
# Composants (ADR-0016 / ADR-0017) : components/<composant>/
# Ordre : un composant après ses dépendances.
# ---------------------------------------------------------------------------
set(VELARYON_COMPONENTS
    core
    data_interface
    data_simulation
    view_model_provider_interface
    logic_widget_interface
    data_reader_interface
    plan_widget_interface
    plan_widget_registry_interface
    widget_logic_dialog
    logic_pages
    plan_window
    valve_control_widget
)
foreach(_component IN LISTS VELARYON_COMPONENTS)
    add_subdirectory(components/${_component})
endforeach()

# ---------------------------------------------------------------------------
# Exécutables : une racine de composition par application (apps/<application>/)
# ---------------------------------------------------------------------------
add_subdirectory(apps/velaryon)
# Déploiement Qt de l'application sérialisé avec celui des démos.
set_property(TARGET VelaryonV3 PROPERTY JOB_POOL_LINK velaryon_qt_deploy)

# ---------------------------------------------------------------------------
# Documentation générée depuis le code (doc-gen/, ADR-0020, ADR-0022), à la demande,
# hors du build normal :
#   - un composant : --target docs_<composant> (cmake/ComponentDocs.cmake) ;
#   - tout : cmake --build --preset docs-windows (ou docs-macos, ou --target docs),
#     qui lance tous les docs_<composant>, puis produit doc-gen/cmake/targets.png
#     (C3 généré : composants et application) et doc-gen/clang-uml/velaryon_packages.
# Outils : clang-uml, Java + plantuml.jar, Graphviz (dot, tred).
# ---------------------------------------------------------------------------
find_program(DOT_EXECUTABLE dot)
get_filename_component(_graphviz_bin_dir "${DOT_EXECUTABLE}" DIRECTORY)
find_program(TRED_EXECUTABLE tred HINTS "${_graphviz_bin_dir}")
if(COMPONENT_DOCS_AVAILABLE AND DOT_EXECUTABLE AND TRED_EXECUTABLE)
    set(_graphviz_build_dir "${CMAKE_BINARY_DIR}/graphviz")
    add_custom_target(docs
        # 1. Graphe des cibles CMake (configuration séparée : ne touche pas au build courant).
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${_graphviz_build_dir}" "${DOCS_DIR}/cmake"
        COMMAND "${CMAKE_COMMAND}" -E copy "${DOCS_DIR}/CMakeGraphVizOptions.cmake" "${_graphviz_build_dir}"
        COMMAND "${CMAKE_COMMAND}" -S "${CMAKE_CURRENT_SOURCE_DIR}" -B "${_graphviz_build_dir}"
                -G "${CMAKE_GENERATOR}" "-DCMAKE_PREFIX_PATH=${CMAKE_PREFIX_PATH}"
                "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
                -DBUILD_TESTING=OFF -DVELARYON_BUILD_DEMOS=OFF
                "--graphviz=${DOCS_DIR}/cmake/targets.dot"
        #    Réduction transitive (tred) : si A -> B -> C, la flèche directe A -> C disparaît.
        COMMAND "${TRED_EXECUTABLE}" -o "${DOCS_DIR}/cmake/targets_reduced.dot" "${DOCS_DIR}/cmake/targets.dot"
        COMMAND "${DOT_EXECUTABLE}" -Tpng "${DOCS_DIR}/cmake/targets_reduced.dot" -o "${DOCS_DIR}/cmake/targets.png"
        # 2. Dépendances entre namespaces (les diagrammes des composants sont faits par docs_<composant>).
        COMMAND "${CLANG_UML_EXECUTABLE}" -c "${CMAKE_BINARY_DIR}/clang-uml.yml" -n velaryon_packages -t 16 -q
        COMMAND "${Java_JAVA_EXECUTABLE}" -DPLANTUML_LIMIT_SIZE=16384 -Djava.awt.headless=true
                -jar "${PLANTUML_JAR}" -tpng "${DOCS_DIR}/clang-uml/velaryon_packages.puml"
        WORKING_DIRECTORY "${DOCS_DIR}"
        COMMENT "Génération de doc-gen/ (graphe CMake, dépendances entre namespaces)"
        JOB_POOL component_docs
        VERBATIM)
    get_property(_component_docs_targets GLOBAL PROPERTY COMPONENT_DOCS_TARGETS)
    add_dependencies(docs ${_component_docs_targets})
else()
    add_custom_target(docs
        COMMAND "${CMAKE_COMMAND}" -E echo
                "docs : outil manquant (clang-uml, dot, java, plantuml.jar) ou CMAKE_EXPORT_COMPILE_COMMANDS désactivé."
        VERBATIM)
endif()
