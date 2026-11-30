#include "velaryon/valve_control_widget/ValveControlWidgets.hpp"

#include <QStringList>

#include "velaryon/valve_control_widget/ValveControlWidgetFactory.hpp"

namespace velaryon::valve_control_widget {

velaryon::core::Result<bool, QString> registerValveControlWidgets(
    velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistrar& registrar,
    const std::shared_ptr<velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter>& telemetryPresenter,
    const std::shared_ptr<velaryon::data_interface::state_data::IStateChannelPresenter>& statePresenter,
    QTimer& refreshTimer, const std::vector<ValveControlWidgetPreset>& presets)
{
    QStringList errors;
    for (const ValveControlWidgetPreset& preset : presets) {
        auto registered = registrar.registerFactory(std::make_shared<ValveControlWidgetFactory>(
            preset.typeId, preset.displayName, telemetryPresenter, statePresenter, refreshTimer, preset.defaults));
        if (registered.is_err()) {
            errors << registered.unwrap_err();
        }
    }
    if (!errors.isEmpty()) {
        return velaryon::core::Result<bool, QString>(velaryon::core::err_tag, errors.join(QLatin1Char('\n')));
    }
    return velaryon::core::Result<bool, QString>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::valve_control_widget
