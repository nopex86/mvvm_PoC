#pragma once

#include "velaryon/core/result.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistrar.hpp"

#include <QString>

/**
 * @file DemoWidgets.hpp
 * @brief Afficheurs factices de la démo de plan_window (sortis de l'application, ADR-0018).
 *
 * - « Widget 1 » et « Widget 2 » ont une logique (ILogicWidget) mais aucune
 *   capacité de paramétrage : la fenêtre de logique s'ouvre sans page ;
 * - « Widget 3 » n'en a pas : double-clic sans effet, menu « Paramétrer » grisé.
 */
namespace velaryon::plan_window::demo {

/**
 * @brief Enregistre les trois afficheurs factices.
 * @return Ok(true), ou Err avec un message par afficheur refusé.
 */
velaryon::core::Result<bool, QString>
registerDemoWidgets(velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistrar& registrar);

} // namespace velaryon::plan_window::demo
