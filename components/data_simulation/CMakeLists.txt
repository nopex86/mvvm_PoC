# ---------------------------------------------------------------------------
# velaryon::data_simulation : banc simulé (émetteurs d'état et de télémétrie,
# scénario d'essai). Implémente les présentateurs de data_interface.
# Bibliothèque STATIC en C++ standard, sans Qt (ADR-0016).
# ---------------------------------------------------------------------------
add_library(velaryon_data_simulation STATIC
    src/SimulatedBench.cpp
    src/SimulatedStateChannelPresenter.cpp
    src/SimulatedTelemetryChannelPresenter.cpp
    src/TestBenchScenario.cpp
)
add_library(velaryon::data_simulation ALIAS velaryon_data_simulation)

target_sources(velaryon_data_simulation
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/data_simulation/SimulatedBench.hpp
            include/velaryon/data_simulation/SimulatedStateChannelPresenter.hpp
            include/velaryon/data_simulation/SimulatedTelemetryChannelPresenter.hpp
            include/velaryon/data_simulation/TestBenchScenario.hpp
)
# PUBLIC : les en-têtes dérivent des présentateurs de data_interface, ont des
# membres RingBuffer / Result (core) et un std::thread (Threads).
target_link_libraries(velaryon_data_simulation
    PUBLIC
        velaryon::data_interface
        velaryon::core
        Threads::Threads
)
set_target_properties(velaryon_data_simulation PROPERTIES AUTOMOC OFF)

# ---------------------------------------------------------------------------
# Tests (métier : exécutable de vérification, pas de démo).
# ---------------------------------------------------------------------------
if(BUILD_TESTING)
    add_executable(data_simulation_tests tests/data_simulation_tests.cpp)
    target_link_libraries(data_simulation_tests PRIVATE velaryon::data_simulation)
    set_target_properties(data_simulation_tests PROPERTIES AUTOMOC OFF)
    add_test(NAME data_simulation.data_simulation_tests COMMAND data_simulation_tests)
endif()

# En-têtes publics compilés ensemble (cible data_simulation_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_data_simulation, ADR-0022).
add_component_header_check(data_simulation)
add_component_docs(data_simulation)
