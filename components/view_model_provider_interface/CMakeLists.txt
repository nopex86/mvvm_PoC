# ---------------------------------------------------------------------------
# velaryon::view_model_provider_interface : contrat d'une vue qui expose son View-Model (IViewModelProvider).
# Interface d'entrée, bibliothèque d'en-têtes (INTERFACE), sans Qt (ADR-0016).
# ---------------------------------------------------------------------------
add_library(velaryon_view_model_provider_interface INTERFACE)
add_library(velaryon::view_model_provider_interface ALIAS velaryon_view_model_provider_interface)

target_sources(velaryon_view_model_provider_interface
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/view_model_provider_interface/IViewModelProvider.hpp
)
# Aucune dépendance : QObject n'y est que déclaré à l'avance (pointeur), sans
# include ni lien Qt. Les implémentations, elles, dépendent de Qt.

# En-têtes publics compilés ensemble (cible view_model_provider_interface_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_view_model_provider_interface, ADR-0022).
add_component_header_check(view_model_provider_interface)
add_component_docs(view_model_provider_interface)
