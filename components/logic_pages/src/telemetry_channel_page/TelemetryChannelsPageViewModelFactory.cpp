#include "velaryon/logic_pages/telemetry_channel_page/TelemetryChannelsPageViewModelFactory.hpp"

#include <utility>

#include "velaryon/data_reader_interface/telemetry_data_reader/ITelemetryChannelReader.hpp"
#include "telemetry_channel_page/TelemetryChannelsPageViewModel.hpp"

namespace velaryon::logic_pages::telemetry_channel_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

TelemetryChannelsPageViewModelFactory::TelemetryChannelsPageViewModelFactory(
    std::shared_ptr<ITelemetryChannelPresenter> telemetryChannelPresenter)
    : m_telemetryChannelPresenter(std::move(telemetryChannelPresenter))
{
}

bool TelemetryChannelsPageViewModelFactory::isRelevantFor(const ILogicWidget& logicWidget) const
{
    return dynamic_cast<const velaryon::data_reader_interface::telemetry_data_reader::ITelemetryChannelReader*>(&logicWidget) !=
           nullptr;
}

Result<QPointer<BasePageViewModel>, QString>
TelemetryChannelsPageViewModelFactory::createViewModel(ILogicWidget& logicWidget, QObject* parent) const
{
    auto* logicObject = dynamic_cast<QObject*>(&logicWidget);
    if (logicObject == nullptr) {
        return Result<QPointer<BasePageViewModel>, QString>(
            velaryon::core::err_tag, QObject::tr("L'afficheur édité n'est pas un QObject."));
    }
    // Possédé par le parent Qt fourni.
    QPointer<BasePageViewModel> page = new TelemetryChannelsPageViewModel(m_telemetryChannelPresenter, *logicObject, parent);
    return Result<QPointer<BasePageViewModel>, QString>(velaryon::core::ok_tag, page);
}

} // namespace velaryon::logic_pages::telemetry_channel_page
