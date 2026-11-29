#include "velaryon/logic_pages/display_state_page/DisplayStatePageViewModelFactory.hpp"

#include <utility>

#include "velaryon/data_reader_interface/state_data_reader/IStateDisplay.hpp"
#include "display_state_page/DisplayStatePageViewModel.hpp"

namespace velaryon::logic_pages::display_state_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

DisplayStatePageViewModelFactory::DisplayStatePageViewModelFactory(
    std::shared_ptr<IStateChannelPresenter> stateChannelPresenter)
    : m_stateChannelPresenter(std::move(stateChannelPresenter))
{
}

bool DisplayStatePageViewModelFactory::isRelevantFor(const ILogicWidget& logicWidget) const
{
    return dynamic_cast<const velaryon::data_reader_interface::state_data_reader::IStateDisplay*>(&logicWidget) != nullptr;
}

Result<QPointer<BasePageViewModel>, QString>
DisplayStatePageViewModelFactory::createViewModel(ILogicWidget& logicWidget, QObject* parent) const
{
    auto* logicObject = dynamic_cast<QObject*>(&logicWidget);
    if (logicObject == nullptr) {
        return Result<QPointer<BasePageViewModel>, QString>(
            velaryon::core::err_tag, QObject::tr("L'afficheur édité n'est pas un QObject."));
    }
    // Possédé par le parent Qt fourni.
    QPointer<BasePageViewModel> page = new DisplayStatePageViewModel(m_stateChannelPresenter, *logicObject, parent);
    return Result<QPointer<BasePageViewModel>, QString>(velaryon::core::ok_tag, page);
}

} // namespace velaryon::logic_pages::display_state_page
