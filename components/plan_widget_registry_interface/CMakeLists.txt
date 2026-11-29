# ---------------------------------------------------------------------------
# velaryon::plan_widget_registry_interface : accès au registre des fabriques
# d'afficheurs, en lecture (palette, plan) et en écriture (façades
# d'assemblage des afficheurs). Interface d'entrée, bibliothèque d'en-têtes
# (INTERFACE) (ADR-0016, ADR-0018). Implémentée par plan_window.
# ---------------------------------------------------------------------------
add_library(velaryon_plan_widget_registry_interface INTERFACE)
add_library(velaryon::plan_widget_registry_interface ALIAS velaryon_plan_widget_registry_interface)

target_sources(velaryon_plan_widget_registry_interface
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistrar.hpp
            include/velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistry.hpp
)
# IPlanWidgetFactory, Result et QString dans les signatures.
target_link_libraries(velaryon_plan_widget_registry_interface
    INTERFACE
        velaryon::plan_widget_interface
        velaryon::core
)

# En-têtes publics compilés ensemble (cible plan_widget_registry_interface_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_plan_widget_registry_interface, ADR-0022).
add_component_header_check(plan_widget_registry_interface)
add_component_docs(plan_widget_registry_interface)
