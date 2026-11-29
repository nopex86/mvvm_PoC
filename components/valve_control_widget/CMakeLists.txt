# ---------------------------------------------------------------------------
# velaryon::valve_control_widget : afficheur de contrôle d'une vanne, posable
# sur le plan et paramétrable par la fenêtre de logique. Bibliothèque STATIC Qt
# (ADR-0016). Façade registerValveControlWidgets (ADR-0018).
# Tous les en-têtes sont publics : la fabrique dérive de
# PlanWidgetFactory<ValveControlWidget, ValveControlWidgetViewModel>, qui exige
# les types complets de la vue et du View-Model.
# ---------------------------------------------------------------------------
add_library(velaryon_valve_control_widget STATIC
    src/ValveControlWidget.cpp
    src/ValveControlWidgetFactory.cpp
    src/ValveControlWidgetViewModel.cpp
    src/ValveControlWidgets.cpp
)
add_library(velaryon::valve_control_widget ALIAS velaryon_valve_control_widget)

target_sources(velaryon_valve_control_widget
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/valve_control_widget/ValveControlWidget.hpp
            include/velaryon/valve_control_widget/ValveControlWidgetChannelDefaults.hpp
            include/velaryon/valve_control_widget/ValveControlWidgetFactory.hpp
            include/velaryon/valve_control_widget/ValveControlWidgetPresentation.hpp
            include/velaryon/valve_control_widget/ValveControlWidgetViewModel.hpp
            include/velaryon/valve_control_widget/ValveControlWidgets.hpp
)
# PUBLIC : toutes les entrées implémentées ou utilisées (plan_widget_interface,
# plan_widget_registry_interface pour la façade,
# logic_widget_interface, data_reader_interface, view_model_provider_interface)
# et les présentateurs reçus (data_interface) apparaissent dans les en-têtes.
target_link_libraries(velaryon_valve_control_widget
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Widgets
        velaryon::plan_widget_interface
        velaryon::plan_widget_registry_interface
        velaryon::data_reader_interface
        velaryon::logic_widget_interface
        velaryon::view_model_provider_interface
        velaryon::data_interface
        velaryon::core
)
target_compile_definitions(velaryon_valve_control_widget PRIVATE QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII)
set_target_properties(velaryon_valve_control_widget PROPERTIES AUTOMOC ON)
if(MSVC)
    target_compile_options(velaryon_valve_control_widget PRIVATE /utf-8)
endif()

# ---------------------------------------------------------------------------
# Démo (composant d'IHM, ADR-0019) : une vanne SV01 seule, hors du plan,
# alimentée par le banc simulé.
# ---------------------------------------------------------------------------
velaryon_add_demo(valve_control_widget_demo
    SOURCES
        demo/main.cpp
    LIBRARIES
        velaryon::valve_control_widget
        velaryon::data_simulation
)

# En-têtes publics compilés ensemble (cible valve_control_widget_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_valve_control_widget, ADR-0022).
add_component_header_check(valve_control_widget)
add_component_docs(valve_control_widget)
