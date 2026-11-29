#include "velaryon/logic_pages/command_channel_page/CommandChannelsPageViewFactory.hpp"

#include "command_channel_page/CommandChannelsPage.hpp"
#include "command_channel_page/CommandChannelsPageViewModel.hpp"

namespace velaryon::logic_pages::command_channel_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageView;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

bool CommandChannelsPageViewFactory::isRelevantFor(const BasePageViewModel& page) const
{
    return dynamic_cast<const CommandChannelsPageViewModel*>(&page) != nullptr;
}

Result<QPointer<BasePageView>, QString> CommandChannelsPageViewFactory::createView(BasePageViewModel& page,
                                                                                 QWidget* parent) const
{
    auto* viewModel = dynamic_cast<CommandChannelsPageViewModel*>(&page);
    if (viewModel == nullptr) {
        return Result<QPointer<BasePageView>, QString>(velaryon::core::err_tag,
                                                      QObject::tr("View-Model de page non pris en charge."));
    }
    // Possédée par le parent Qt fourni.
    QPointer<BasePageView> view = new CommandChannelsPage(*viewModel, parent);
    return Result<QPointer<BasePageView>, QString>(velaryon::core::ok_tag, view);
}

} // namespace velaryon::logic_pages::command_channel_page
