# ---------------------------------------------------------------------------
# velaryon::plan_widget_interface : écrire un afficheur posable sur le plan
# (IPlanWidgetFactory et le modèle PlanWidgetFactory<TView, TViewModel>).
# Interface d'entrée, bibliothèque d'en-têtes (INTERFACE) (ADR-0016).
# ---------------------------------------------------------------------------
add_library(velaryon_plan_widget_interface INTERFACE)
add_library(velaryon::plan_widget_interface ALIAS velaryon_plan_widget_interface)

target_sources(velaryon_plan_widget_interface
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/plan_widget_interface/IPlanWidgetFactory.hpp
            include/velaryon/plan_widget_interface/PlanWidgetFactory.hpp
)
# QWidget / QSizeF dans les signatures, Result en retour de création,
# IViewModelProvider exigé des vues par PlanWidgetFactory.
target_link_libraries(velaryon_plan_widget_interface
    INTERFACE
        Qt${QT_VERSION_MAJOR}::Widgets
        velaryon::view_model_provider_interface
        velaryon::core
)

# En-têtes publics compilés ensemble (cible plan_widget_interface_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_plan_widget_interface, ADR-0022).
add_component_header_check(plan_widget_interface)
add_component_docs(plan_widget_interface)
