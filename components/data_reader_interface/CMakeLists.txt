# ---------------------------------------------------------------------------
# velaryon::data_reader_interface : capacités de paramétrage d'un afficheur
# (lecture de canaux d'état et de télémétrie, émission de commandes, affichage
# d'état) et leurs paramètres.
# Interface d'entrée, bibliothèque d'en-têtes (INTERFACE), sans Qt (ADR-0016).
# ---------------------------------------------------------------------------
add_library(velaryon_data_reader_interface INTERFACE)
add_library(velaryon::data_reader_interface ALIAS velaryon_data_reader_interface)

target_sources(velaryon_data_reader_interface
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/data_reader_interface/state_data_reader/CommandChannelParameters.hpp
            include/velaryon/data_reader_interface/state_data_reader/DisplayStateChannelParameters.hpp
            include/velaryon/data_reader_interface/state_data_reader/DisplayStateValueParameters.hpp
            include/velaryon/data_reader_interface/state_data_reader/ICommandEmitter.hpp
            include/velaryon/data_reader_interface/state_data_reader/IStateChannelReader.hpp
            include/velaryon/data_reader_interface/state_data_reader/IStateDisplay.hpp
            include/velaryon/data_reader_interface/state_data_reader/StateChannelParameters.hpp
            include/velaryon/data_reader_interface/state_data_reader/StateValueParameters.hpp
            include/velaryon/data_reader_interface/telemetry_data_reader/ITelemetryChannelReader.hpp
            include/velaryon/data_reader_interface/telemetry_data_reader/TelemetryChannelParameters.hpp
)
# Result apparaît dans les signatures des capacités.
target_link_libraries(velaryon_data_reader_interface INTERFACE velaryon::core)

# En-têtes publics compilés ensemble (cible data_reader_interface_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_data_reader_interface, ADR-0022).
add_component_header_check(data_reader_interface)
add_component_docs(data_reader_interface)
