#pragma once

#include <memory>

#include <QPointer>
#include <QSizeF>
#include <QString>
#include <QTimer>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"
#include "velaryon/plan_widget_interface/PlanWidgetFactory.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetChannelDefaults.hpp"
#include "velaryon/valve_control_widget/ValveControlWidget.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetViewModel.hpp"

namespace velaryon::valve_control_widget {

/**
 * @brief Fabrique d'un widget de contrôle de vanne posable sur le plan.
 *
 * Une fabrique par type de vanne préconfigurée (canaux par défaut), créée et
 * enregistrée par registerValveControlWidgets(). La racine de composition
 * propose une vanne : « Contrôle vanne SV01 » (Position SV01, Amont PS01,
 * Aval PS03), bloquée sur TEST = ARMED / FIRE.
 */
class ValveControlWidgetFactory final
    : public velaryon::plan_widget_interface::PlanWidgetFactory<ValveControlWidget, ValveControlWidgetViewModel> {
public:
    using ITelemetryChannelPresenter = velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter;
    using IStateChannelPresenter = velaryon::data_interface::state_data::IStateChannelPresenter;

    /**
     * @brief Construit la fabrique.
     * @param typeId Identifiant stable du type (ex. "valve_control_widget.SV01").
     * @param displayName Nom affiché dans la palette.
     * @param telemetryPresenter Accès à la télémétrie, transmis aux View-Models.
     * @param statePresenter Accès aux états, transmis aux View-Models.
     * @param refreshTimer Timer de rafraîchissement partagé (observé, non possédé).
     * @param defaults Assignation initiale des canaux de chaque nouvelle vanne.
     */
    ValveControlWidgetFactory(QString typeId, QString displayName,
                              std::shared_ptr<ITelemetryChannelPresenter> telemetryPresenter,
                              std::shared_ptr<IStateChannelPresenter> statePresenter, QTimer& refreshTimer,
                              const ValveControlWidgetChannelDefaults& defaults);

    QString typeId() const override;
    QString displayName() const override;
    /// @brief Taille naturelle du widget (celle de la maquette).
    QSizeF defaultSize() const override;

protected:
    velaryon::core::Result<std::unique_ptr<ValveControlWidgetViewModel>, QString> createViewModel() override;

private:
    QString m_typeId;
    QString m_displayName;
    /// Presenters partagés, transmis à chaque View-Model créé.
    std::shared_ptr<ITelemetryChannelPresenter> m_telemetryPresenter;
    std::shared_ptr<IStateChannelPresenter> m_statePresenter;
    /// Observé (QPointer), possédé par la racine de composition.
    QPointer<QTimer> m_refreshTimer;
    /// Possédé par valeur.
    ValveControlWidgetChannelDefaults m_defaults;
};

} // namespace velaryon::valve_control_widget
