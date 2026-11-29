# ---------------------------------------------------------------------------
# velaryon::data_interface : contrats des canaux d'état et de télémétrie
# (données, présentateurs, observateurs). Bibliothèque d'en-têtes (INTERFACE),
# en C++ standard, sans Qt (ADR-0016).
# ---------------------------------------------------------------------------
add_library(velaryon_data_interface INTERFACE)
add_library(velaryon::data_interface ALIAS velaryon_data_interface)

target_sources(velaryon_data_interface
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/data_interface/state_data/IStateChannelObserver.hpp
            include/velaryon/data_interface/state_data/IStateChannelPresenter.hpp
            include/velaryon/data_interface/state_data/State.hpp
            include/velaryon/data_interface/state_data/StateChannel.hpp
            include/velaryon/data_interface/state_data/StateValue.hpp
            include/velaryon/data_interface/telemetry_data/Calibration.hpp
            include/velaryon/data_interface/telemetry_data/ITelemetryChannelObserver.hpp
            include/velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp
            include/velaryon/data_interface/telemetry_data/Telemetry.hpp
            include/velaryon/data_interface/telemetry_data/TelemetryChannel.hpp
            include/velaryon/data_interface/telemetry_data/TelemetryChannelConstraint.hpp
)
# Result apparaît dans les signatures des présentateurs.
target_link_libraries(velaryon_data_interface INTERFACE velaryon::core)

# Pas de test propre : contrats sans logique. Ils sont exercés par les tests
# de data_simulation (implémentation simulée des présentateurs).

# En-têtes publics compilés ensemble (cible data_interface_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_data_interface, ADR-0022).
add_component_header_check(data_interface)
add_component_docs(data_interface)
