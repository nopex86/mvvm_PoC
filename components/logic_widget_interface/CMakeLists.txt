# ---------------------------------------------------------------------------
# velaryon::logic_widget_interface : marqueur d'un afficheur dont la logique est paramétrable (ILogicWidget).
# Interface d'entrée, bibliothèque d'en-têtes (INTERFACE), sans Qt (ADR-0016).
# ---------------------------------------------------------------------------
add_library(velaryon_logic_widget_interface INTERFACE)
add_library(velaryon::logic_widget_interface ALIAS velaryon_logic_widget_interface)

target_sources(velaryon_logic_widget_interface
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/logic_widget_interface/ILogicWidget.hpp
)
# Aucune dépendance.

# En-têtes publics compilés ensemble (cible logic_widget_interface_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_logic_widget_interface, ADR-0022).
add_component_header_check(logic_widget_interface)
add_component_docs(logic_widget_interface)
