# ---------------------------------------------------------------------------
# Contrôle des en-têtes publics d'un composant (ADR-0023), sur le modèle du test
# « headersclean » de Qt :
#
#   add_component_header_check(<composant>)   # dans le CMakeLists.txt du composant
#
# Génère <build>/components/<composant>/headers.cpp, qui inclut tous les en-têtes
# publics du composant (son FILE_SET HEADERS), et le compile dans la cible
# <composant>_headers (bibliothèque OBJECT, jamais liée), dans le build normal.
# Conséquences :
#   - un en-tête public qui ne compile pas casse le build tout de suite, même si
#     aucun .cpp ne l'inclut encore (conception par les en-têtes d'abord) ;
#   - ce fichier sert d'entrée à clang-uml (add_component_docs) : le diagramme d'un
#     composant existe dès que ses en-têtes existent, et se génère vite.
# Limite : les en-têtes sont compilés ensemble, pas chacun seul ; un include oublié
# peut être masqué par l'en-tête inclus juste avant (règle « propre en-tête en
# premier » des consignes).
# Le fichier généré reste court (chemin loin de la limite de 260 caractères de Windows).
# ---------------------------------------------------------------------------
function(add_component_header_check component)
    set(_target velaryon_${component})
    get_target_property(_headers ${_target} HEADER_SET)
    if(NOT _headers)
        message(FATAL_ERROR "add_component_header_check(${component}) : ${_target} n'a pas d'en-têtes publics (FILE_SET HEADERS).")
    endif()

    set(_content "// Généré par add_component_header_check (cmake/ComponentHeaders.cmake) : ne pas éditer.\n")
    string(APPEND _content "// Inclut tous les en-têtes publics de ${component} pour les compiler.\n")
    foreach(_header IN LISTS _headers)
        get_filename_component(_absolute "${_header}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
        file(RELATIVE_PATH _include "${CMAKE_CURRENT_SOURCE_DIR}/include" "${_absolute}")
        string(APPEND _content "#include \"${_include}\"\n")
    endforeach()
    # Réécrit seulement si le contenu change (pas de recompilation à chaque configuration).
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/headers.cpp" CONTENT "${_content}" @ONLY)

    add_library(${component}_headers OBJECT "${CMAKE_CURRENT_BINARY_DIR}/headers.cpp")
    target_link_libraries(${component}_headers PRIVATE ${_target})
    target_compile_definitions(${component}_headers PRIVATE QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII)
    set_target_properties(${component}_headers PROPERTIES AUTOMOC OFF)
    if(MSVC)
        target_compile_options(${component}_headers PRIVATE /utf-8)
    endif()
endfunction()
