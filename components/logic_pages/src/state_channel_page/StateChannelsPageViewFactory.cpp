#include "velaryon/logic_pages/state_channel_page/StateChannelsPageViewFactory.hpp"

#include "state_channel_page/StateChannelsPage.hpp"
#include "state_channel_page/StateChannelsPageViewModel.hpp"

namespace velaryon::logic_pages::state_channel_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageView;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

bool StateChannelsPageViewFactory::isRelevantFor(const BasePageViewModel& page) const
{
    return dynamic_cast<const StateChannelsPageViewModel*>(&page) != nullptr;
}

Result<QPointer<BasePageView>, QString> StateChannelsPageViewFactory::createView(BasePageViewModel& page,
                                                                                 QWidget* parent) const
{
    auto* viewModel = dynamic_cast<StateChannelsPageViewModel*>(&page);
    if (viewModel == nullptr) {
        return Result<QPointer<BasePageView>, QString>(velaryon::core::err_tag,
                                                      QObject::tr("View-Model de page non pris en charge."));
    }
    // Possédée par le parent Qt fourni.
    QPointer<BasePageView> view = new StateChannelsPage(*viewModel, parent);
    return Result<QPointer<BasePageView>, QString>(velaryon::core::ok_tag, view);
}

} // namespace velaryon::logic_pages::state_channel_page
