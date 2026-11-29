# ---------------------------------------------------------------------------
# Diagrammes générés depuis le code, par composant (ADR-0020, ADR-0022).
#
#   add_component_docs(<composant>)   # dans le CMakeLists.txt du composant
#
# Crée la cible docs_<composant>, à la demande (hors build normal) :
#   cmake --build --preset windows-qt-mingw --target docs_<composant>
# qui produit doc-gen/clang-uml/<composant>.puml|png et, pour un composant compilé,
# <composant>_ownership.puml|png, à partir des modèles component_classes et
# component_ownership de doc-gen/clang-uml.yml.in. La cible docs (CMake principal)
# les lance toutes.
#
# clang-uml lit les .cpp du composant (src/) et headers.cpp, qui inclut tous ses
# en-têtes publics (add_component_header_check, à appeler avant) : le diagramme existe
# dès que les en-têtes existent. Un composant d'en-têtes, sans src/, n'est lu qu'à
# travers headers.cpp et n'a pas de diagramme d'ownership (interfaces et structures de
# paramètres : rien n'y est possédé).
# Une seule génération à la fois (pool Ninja component_docs) : clang-uml est gourmand
# en mémoire. Outils : clang-uml, Java + plantuml.jar ; base de compilation exportée.
# ---------------------------------------------------------------------------
set(DOCS_DIR "${CMAKE_SOURCE_DIR}/doc-gen")
find_program(CLANG_UML_EXECUTABLE clang-uml HINTS "C:/Program Files/clang-uml/bin")
find_package(Java COMPONENTS Runtime QUIET)
find_file(PLANTUML_JAR plantuml.jar
    HINTS "$ENV{LOCALAPPDATA}/Programs/PlantUML" "/opt/homebrew/opt/plantuml/libexec" "/usr/local/opt/plantuml/libexec"
    DOC "Chemin de plantuml.jar")

if(CLANG_UML_EXECUTABLE AND Java_JAVA_EXECUTABLE AND PLANTUML_JAR AND CMAKE_EXPORT_COMPILE_COMMANDS)
    set(COMPONENT_DOCS_AVAILABLE TRUE)
    # Configuration clang-uml avec les chemins de ce build.
    configure_file("${DOCS_DIR}/clang-uml.yml.in" "${CMAKE_BINARY_DIR}/clang-uml.yml" @ONLY)
    set_property(GLOBAL APPEND PROPERTY JOB_POOLS component_docs=1)
else()
    set(COMPONENT_DOCS_AVAILABLE FALSE)
endif()

function(add_component_docs component)
    if(NOT COMPONENT_DOCS_AVAILABLE)
        return()
    endif()
    set(_clang_uml "${CLANG_UML_EXECUTABLE}" -c "${CMAKE_BINARY_DIR}/clang-uml.yml" -t 16 -q
                   --template-var "component=${component}")
    set(_pumls "${DOCS_DIR}/clang-uml/${component}.puml")
    # headers.cpp (add_component_header_check) : tous les en-têtes publics du composant.
    set(_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/headers.cpp")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src")
        # Composant compilé : ses .cpp et ses en-têtes publics ; classes et ownership.
        list(APPEND _clang_uml --template-var "glob=${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp, ${_headers_cpp}")
        set(_ownership_command COMMAND ${_clang_uml} --generate-from-template component_ownership)
        list(APPEND _pumls "${DOCS_DIR}/clang-uml/${component}_ownership.puml")
    else()
        # Composant d'en-têtes (interfaces, structures de paramètres) : ses en-têtes
        # publics seulement ; pas de diagramme d'ownership, il n'y possède rien.
        list(APPEND _clang_uml --template-var "glob=${_headers_cpp}")
        set(_ownership_command "")
    endif()
    add_custom_target(docs_${component}
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${DOCS_DIR}/clang-uml"
        COMMAND ${_clang_uml} --generate-from-template component_classes
        ${_ownership_command}
        COMMAND "${Java_JAVA_EXECUTABLE}" -DPLANTUML_LIMIT_SIZE=16384 -Djava.awt.headless=true
                -jar "${PLANTUML_JAR}" -tpng ${_pumls}
        WORKING_DIRECTORY "${DOCS_DIR}"
        COMMENT "Diagrammes du composant ${component} (doc-gen/clang-uml/${component}*.puml|png)"
        JOB_POOL component_docs
        VERBATIM)
    set_property(GLOBAL APPEND PROPERTY COMPONENT_DOCS_TARGETS docs_${component})
endfunction()
