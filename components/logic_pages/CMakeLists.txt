# ---------------------------------------------------------------------------
# velaryon::logic_pages : pages de la fenêtre de logique (State, Telemetry,
# Command, Display State) et leurs composants de page. Bibliothèque STATIC Qt
# (ADR-0016). Publics (include/) : la façade createPageFactories (ADR-0018) et
# les fabriques de pages, transmises à widget_logic_dialog. Les pages,
# leurs View-Models et page_components sont privés (src/).
# ---------------------------------------------------------------------------
add_library(velaryon_logic_pages STATIC
    src/LogicPages.cpp
    src/command_channel_page/CommandChannelsPage.cpp
    src/command_channel_page/CommandChannelsPage.hpp
    src/command_channel_page/CommandChannelsPageViewFactory.cpp
    src/command_channel_page/CommandChannelsPageViewModel.cpp
    src/command_channel_page/CommandChannelsPageViewModel.hpp
    src/command_channel_page/CommandChannelsPageViewModelFactory.cpp
    src/display_state_page/DisplayStatePage.cpp
    src/display_state_page/DisplayStatePage.hpp
    src/display_state_page/DisplayStatePageViewFactory.cpp
    src/display_state_page/DisplayStatePageViewModel.cpp
    src/display_state_page/DisplayStatePageViewModel.hpp
    src/display_state_page/DisplayStatePageViewModelFactory.cpp
    src/page_components/CollapsibleGroup.cpp
    src/page_components/CollapsibleGroup.hpp
    src/page_components/PageComponents.cpp
    src/page_components/PageComponents.hpp
    src/page_components/Row.cpp
    src/page_components/Row.hpp
    src/page_components/SourceChannelOption.hpp
    src/page_components/StateValueOption.hpp
    src/state_channel_page/StateChannelsPage.cpp
    src/state_channel_page/StateChannelsPage.hpp
    src/state_channel_page/StateChannelsPageViewFactory.cpp
    src/state_channel_page/StateChannelsPageViewModel.cpp
    src/state_channel_page/StateChannelsPageViewModel.hpp
    src/state_channel_page/StateChannelsPageViewModelFactory.cpp
    src/state_channel_page/StateValueRow.hpp
    src/telemetry_channel_page/TelemetryChannelsPage.cpp
    src/telemetry_channel_page/TelemetryChannelsPage.hpp
    src/telemetry_channel_page/TelemetryChannelsPageViewFactory.cpp
    src/telemetry_channel_page/TelemetryChannelsPageViewModel.cpp
    src/telemetry_channel_page/TelemetryChannelsPageViewModel.hpp
    src/telemetry_channel_page/TelemetryChannelsPageViewModelFactory.cpp
)
add_library(velaryon::logic_pages ALIAS velaryon_logic_pages)

target_sources(velaryon_logic_pages
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/logic_pages/LogicPages.hpp
            include/velaryon/logic_pages/command_channel_page/CommandChannelsPageViewFactory.hpp
            include/velaryon/logic_pages/command_channel_page/CommandChannelsPageViewModelFactory.hpp
            include/velaryon/logic_pages/display_state_page/DisplayStatePageViewFactory.hpp
            include/velaryon/logic_pages/display_state_page/DisplayStatePageViewModelFactory.hpp
            include/velaryon/logic_pages/state_channel_page/StateChannelsPageViewFactory.hpp
            include/velaryon/logic_pages/state_channel_page/StateChannelsPageViewModelFactory.hpp
            include/velaryon/logic_pages/telemetry_channel_page/TelemetryChannelsPageViewFactory.hpp
            include/velaryon/logic_pages/telemetry_channel_page/TelemetryChannelsPageViewModelFactory.hpp
)
# En-têtes privés : inclus depuis src/ (ex. "page_components/Row.hpp").
target_include_directories(velaryon_logic_pages PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# PUBLIC : les fabriques réalisent les entrées page_interface (Qt), reçoivent
# des présentateurs de data_interface et renvoient des Result.
# PRIVATE : les capacités de data_reader_interface ne servent qu'aux pages.
target_link_libraries(velaryon_logic_pages
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Widgets
        velaryon::widget_logic_dialog
        velaryon::data_interface
        velaryon::core
    PRIVATE
        velaryon::data_reader_interface
)
target_compile_definitions(velaryon_logic_pages PRIVATE QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII)
set_target_properties(velaryon_logic_pages PROPERTIES AUTOMOC ON)
if(MSVC)
    target_compile_options(velaryon_logic_pages PRIVATE /utf-8)
endif()

# ---------------------------------------------------------------------------
# Démo (composant d'IHM, ADR-0019) : la fenêtre de logique avec les quatre
# pages, sur un afficheur factice doté des quatre capacités ; banc simulé.
# ---------------------------------------------------------------------------
velaryon_add_demo(logic_pages_demo
    SOURCES
        demo/main.cpp
    LIBRARIES
        velaryon::logic_pages
        velaryon::widget_logic_dialog
        velaryon::data_reader_interface
        velaryon::logic_widget_interface
        velaryon::data_simulation
        velaryon::core
)

# En-têtes publics compilés ensemble (cible logic_pages_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_logic_pages, ADR-0022).
add_component_header_check(logic_pages)
add_component_docs(logic_pages)
