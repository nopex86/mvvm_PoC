# ---------------------------------------------------------------------------
# velaryon::core : fondations en C++ standard (Result, RingBuffer).
# Bibliothèque d'en-têtes (INTERFACE), sans Qt ni autre dépendance (ADR-0016).
# ---------------------------------------------------------------------------
add_library(velaryon_core INTERFACE)
add_library(velaryon::core ALIAS velaryon_core)

target_sources(velaryon_core
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/core/result.hpp
            include/velaryon/core/ring_buffer/RingBuffer.hpp
)
target_compile_features(velaryon_core INTERFACE cxx_std_20)
if(MSVC)
    target_compile_options(velaryon_core INTERFACE /utf-8)
endif()

# ---------------------------------------------------------------------------
# Tests (métier : exécutables de vérification, pas de démo).
# ---------------------------------------------------------------------------
if(BUILD_TESTING)
    foreach(_test IN ITEMS result_tests ring_buffer_tests)
        add_executable(core_${_test} tests/${_test}.cpp)
        target_link_libraries(core_${_test} PRIVATE velaryon::core)
        set_target_properties(core_${_test} PROPERTIES AUTOMOC OFF)
        add_test(NAME core.${_test} COMMAND core_${_test})
    endforeach()
endif()

# En-têtes publics compilés ensemble (cible core_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_core, ADR-0022).
add_component_header_check(core)
add_component_docs(core)
