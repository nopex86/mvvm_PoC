#include "velaryon/logic_pages/telemetry_channel_page/TelemetryChannelsPageViewFactory.hpp"

#include "telemetry_channel_page/TelemetryChannelsPage.hpp"
#include "telemetry_channel_page/TelemetryChannelsPageViewModel.hpp"

namespace velaryon::logic_pages::telemetry_channel_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageView;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

bool TelemetryChannelsPageViewFactory::isRelevantFor(const BasePageViewModel& page) const
{
    return dynamic_cast<const TelemetryChannelsPageViewModel*>(&page) != nullptr;
}

Result<QPointer<BasePageView>, QString> TelemetryChannelsPageViewFactory::createView(BasePageViewModel& page,
                                                                                     QWidget* parent) const
{
    auto* viewModel = dynamic_cast<TelemetryChannelsPageViewModel*>(&page);
    if (viewModel == nullptr) {
        return Result<QPointer<BasePageView>, QString>(velaryon::core::err_tag,
                                                      QObject::tr("View-Model de page non pris en charge."));
    }
    // Possédée par le parent Qt fourni.
    QPointer<BasePageView> view = new TelemetryChannelsPage(*viewModel, parent);
    return Result<QPointer<BasePageView>, QString>(velaryon::core::ok_tag, view);
}

} // namespace velaryon::logic_pages::telemetry_channel_page
