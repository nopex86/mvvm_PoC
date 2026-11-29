#include "velaryon/logic_pages/display_state_page/DisplayStatePageViewFactory.hpp"

#include "display_state_page/DisplayStatePage.hpp"
#include "display_state_page/DisplayStatePageViewModel.hpp"

namespace velaryon::logic_pages::display_state_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageView;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

bool DisplayStatePageViewFactory::isRelevantFor(const BasePageViewModel& page) const
{
    return dynamic_cast<const DisplayStatePageViewModel*>(&page) != nullptr;
}

Result<QPointer<BasePageView>, QString> DisplayStatePageViewFactory::createView(BasePageViewModel& page,
                                                                                 QWidget* parent) const
{
    auto* viewModel = dynamic_cast<DisplayStatePageViewModel*>(&page);
    if (viewModel == nullptr) {
        return Result<QPointer<BasePageView>, QString>(velaryon::core::err_tag,
                                                      QObject::tr("View-Model de page non pris en charge."));
    }
    // Possédée par le parent Qt fourni.
    QPointer<BasePageView> view = new DisplayStatePage(*viewModel, parent);
    return Result<QPointer<BasePageView>, QString>(velaryon::core::ok_tag, view);
}

} // namespace velaryon::logic_pages::display_state_page
