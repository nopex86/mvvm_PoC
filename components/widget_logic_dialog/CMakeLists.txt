# ---------------------------------------------------------------------------
# velaryon::widget_logic_dialog : cadre de la fenêtre de logique d'un afficheur
# (WidgetLogicDialogView / ViewModel) et son entrée page_interface, qui permet
# d'écrire une page du dialog. Bibliothèque STATIC Qt (ADR-0016).
# Les pages elles-mêmes sont dans le composant logic_pages.
# ---------------------------------------------------------------------------
add_library(velaryon_widget_logic_dialog STATIC
    src/WidgetLogicDialogView.cpp
    src/WidgetLogicDialogViewModel.cpp
    src/page_interface/BasePageView.cpp
    src/page_interface/BasePageViewModel.cpp
)
add_library(velaryon::widget_logic_dialog ALIAS velaryon_widget_logic_dialog)

target_sources(velaryon_widget_logic_dialog
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/widget_logic_dialog/WidgetLogicDialogView.hpp
            include/velaryon/widget_logic_dialog/WidgetLogicDialogViewModel.hpp
            include/velaryon/widget_logic_dialog/page_interface/BasePageView.hpp
            include/velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp
            include/velaryon/widget_logic_dialog/page_interface/IPageViewFactory.hpp
            include/velaryon/widget_logic_dialog/page_interface/IPageViewModelFactory.hpp
)
# PUBLIC : QWidget / QObject en base des vues et View-Models, IViewModelProvider
# implémenté par les vues, ILogicWidget et Result dans les signatures.
target_link_libraries(velaryon_widget_logic_dialog
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Widgets
        velaryon::logic_widget_interface
        velaryon::view_model_provider_interface
        velaryon::core
)
target_compile_definitions(velaryon_widget_logic_dialog PRIVATE QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII)
set_target_properties(velaryon_widget_logic_dialog PROPERTIES AUTOMOC ON)
if(MSVC)
    target_compile_options(velaryon_widget_logic_dialog PRIVATE /utf-8)
endif()

# ---------------------------------------------------------------------------
# Démo (composant d'IHM, ADR-0019) : le cadre de la fenêtre de logique avec
# deux pages factices, sans logic_pages.
# ---------------------------------------------------------------------------
velaryon_add_demo(widget_logic_dialog_demo
    SOURCES
        demo/main.cpp
    LIBRARIES
        velaryon::widget_logic_dialog
        velaryon::logic_widget_interface
        velaryon::core
)

# En-têtes publics compilés ensemble (cible widget_logic_dialog_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_widget_logic_dialog, ADR-0022).
add_component_header_check(widget_logic_dialog)
add_component_docs(widget_logic_dialog)
