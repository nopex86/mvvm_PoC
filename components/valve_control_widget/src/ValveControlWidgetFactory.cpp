#include "velaryon/valve_control_widget/ValveControlWidgetFactory.hpp"

#include <utility>

namespace velaryon::valve_control_widget {

using velaryon::core::Result;

ValveControlWidgetFactory::ValveControlWidgetFactory(QString typeId, QString displayName,
                                                     std::shared_ptr<ITelemetryChannelPresenter> telemetryPresenter,
                                                     std::shared_ptr<IStateChannelPresenter> statePresenter,
                                                     QTimer& refreshTimer, const ValveControlWidgetChannelDefaults& defaults)
    : m_typeId(std::move(typeId))
    , m_displayName(std::move(displayName))
    , m_telemetryPresenter(std::move(telemetryPresenter))
    , m_statePresenter(std::move(statePresenter))
    , m_refreshTimer(&refreshTimer)
    , m_defaults(defaults)
{
}

QString ValveControlWidgetFactory::typeId() const
{
    return m_typeId;
}

QString ValveControlWidgetFactory::displayName() const
{
    return m_displayName;
}

QSizeF ValveControlWidgetFactory::defaultSize() const
{
    // L'aperçu affiche des textes courts (« Open ») : on garde une marge pour
    // les textes réels plus longs (« OUVERTE », ΔP à deux chiffres).
    constexpr QSize kMinimumDefaultSize(300, 180);
    const ValveControlWidget preview;
    return QSizeF(preview.sizeHint().expandedTo(kMinimumDefaultSize));
}

Result<std::unique_ptr<ValveControlWidgetViewModel>, QString> ValveControlWidgetFactory::createViewModel()
{
    using ViewModelResult = Result<std::unique_ptr<ValveControlWidgetViewModel>, QString>;
    if (m_refreshTimer.isNull()) {
        return ViewModelResult(velaryon::core::err_tag, QObject::tr("Timer de rafraîchissement des vannes détruit."));
    }
    return ViewModelResult(velaryon::core::ok_tag,
                           std::make_unique<ValveControlWidgetViewModel>(m_telemetryPresenter, m_statePresenter,
                                                                         *m_refreshTimer, m_defaults));
}

} // namespace velaryon::valve_control_widget
