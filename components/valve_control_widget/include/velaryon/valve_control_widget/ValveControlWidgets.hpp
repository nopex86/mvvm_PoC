#pragma once

#include <memory>
#include <vector>

#include <QString>
#include <QTimer>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistrar.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetChannelDefaults.hpp"

/**
 * @file ValveControlWidgets.hpp
 * @brief Façade d'assemblage des contrôles de vanne (ADR-0018).
 */
namespace velaryon::valve_control_widget {

/// Contrôle de vanne préconfiguré, proposé dans la palette.
struct ValveControlWidgetPreset {
    /// Identifiant du type d'afficheur (unique dans le registre).
    QString typeId;
    /// Nom affiché dans la palette.
    QString displayName;
    /// Canaux par défaut de la vanne.
    ValveControlWidgetChannelDefaults defaults;
};

/**
 * @brief Enregistre une fabrique de contrôle de vanne par préréglage.
 * @param registrar Registre des afficheurs (écriture).
 * @param telemetryPresenter Canaux de télémétrie (pressions amont / aval).
 * @param statePresenter Canaux d'état (position de vanne, état de l'essai).
 * @param refreshTimer Timer de rafraîchissement partagé ; doit survivre aux afficheurs.
 * @param presets Vannes à proposer, dans l'ordre de la palette.
 * @return Ok(true) si tout est enregistré, sinon Err avec un message par
 *         préréglage refusé (les autres sont enregistrés).
 */
velaryon::core::Result<bool, QString> registerValveControlWidgets(
    velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistrar& registrar,
    const std::shared_ptr<velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter>& telemetryPresenter,
    const std::shared_ptr<velaryon::data_interface::state_data::IStateChannelPresenter>& statePresenter,
    QTimer& refreshTimer, const std::vector<ValveControlWidgetPreset>& presets);

} // namespace velaryon::valve_control_widget
