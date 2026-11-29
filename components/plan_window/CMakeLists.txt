# ---------------------------------------------------------------------------
# velaryon::plan_window : fenêtre du plan (plan éditable, overlay d'édition,
# palette, registre des fabriques d'afficheurs). Bibliothèque STATIC Qt (ADR-0016).
# Public : ce que la racine de composition utilise (PlanWindow, PlanViewModel,
# PlanWidgetFactoryRegistry) et ce que leurs en-têtes incluent. Le reste est
# privé (src/).
# ---------------------------------------------------------------------------
add_library(velaryon_plan_window STATIC
    src/overlay/EditOverlay.cpp
    src/overlay/palette/PaletteItem.cpp
    src/overlay/palette/PaletteItem.hpp
    src/overlay/palette/WidgetPalette.cpp
    src/overlay/palette/WidgetPreview.cpp
    src/overlay/palette/WidgetPreview.hpp
    src/plan/editable_item/EditableWidgetItem.cpp
    src/plan/editable_item/ResizeInteraction.cpp
    src/plan/ItemContextMenu.cpp
    src/plan/ItemContextMenu.hpp
    src/plan/PlanView.cpp
    src/plan/PlanViewModel.cpp
    src/plan/StackOrder.cpp
    src/plan/StackOrder.hpp
    src/PlanWindow.cpp
    src/widget_catalog/PlanWidgetFactoryRegistry.cpp
    src/widget_catalog/WidgetMimeData.cpp
    src/widget_catalog/WidgetMimeData.hpp
)
add_library(velaryon::plan_window ALIAS velaryon_plan_window)

target_sources(velaryon_plan_window
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            include/velaryon/plan_window/overlay/EditOverlay.hpp
            include/velaryon/plan_window/overlay/palette/WidgetPalette.hpp
            include/velaryon/plan_window/plan/editable_item/EditableWidgetItem.hpp
            include/velaryon/plan_window/plan/editable_item/ResizeHandle.hpp
            include/velaryon/plan_window/plan/editable_item/ResizeInteraction.hpp
            include/velaryon/plan_window/plan/layout_store_interface/IPlanLayoutStore.hpp
            include/velaryon/plan_window/plan/layout_store_interface/PlacedWidget.hpp
            include/velaryon/plan_window/plan/layout_store_interface/PlanLayout.hpp
            include/velaryon/plan_window/plan/PlanView.hpp
            include/velaryon/plan_window/plan/PlanViewModel.hpp
            include/velaryon/plan_window/PlanWindow.hpp
            include/velaryon/plan_window/widget_catalog/PlanWidgetFactoryRegistry.hpp
)
# En-têtes privés : inclus depuis src/ (ex. "plan/StackOrder.hpp").
target_include_directories(velaryon_plan_window PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# PUBLIC : types présents dans les en-têtes publics (fabriques d'afficheurs,
# fabriques de pages du dialog, IViewModelProvider, Result, Qt).
# PRIVATE : ILogicWidget ne sert qu'à ouvrir le dialog depuis PlanView.cpp.
target_link_libraries(velaryon_plan_window
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Widgets
        velaryon::plan_widget_interface
        velaryon::plan_widget_registry_interface
        velaryon::widget_logic_dialog
        velaryon::view_model_provider_interface
        velaryon::core
    PRIVATE
        velaryon::logic_widget_interface
)
target_compile_definitions(velaryon_plan_window PRIVATE QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII)
set_target_properties(velaryon_plan_window PROPERTIES AUTOMOC ON)
if(MSVC)
    target_compile_options(velaryon_plan_window PRIVATE /utf-8)
endif()

# ---------------------------------------------------------------------------
# Démo (composant d'IHM, ADR-0019) : le plan seul avec trois afficheurs
# factices (sortis de l'application, ADR-0018).
# ---------------------------------------------------------------------------
velaryon_add_demo(plan_window_demo
    SOURCES
        demo/main.cpp
        demo/DemoWidgets.cpp
        demo/DemoWidgets.hpp
    LIBRARIES
        velaryon::plan_window
        velaryon::plan_widget_registry_interface
        velaryon::plan_widget_interface
        velaryon::logic_widget_interface
        velaryon::view_model_provider_interface
        velaryon::core
)

# En-têtes publics compilés ensemble (cible plan_window_headers, ADR-0023) et diagrammes
# générés du composant (cible docs_plan_window, ADR-0022).
add_component_header_check(plan_window)
add_component_docs(plan_window)
