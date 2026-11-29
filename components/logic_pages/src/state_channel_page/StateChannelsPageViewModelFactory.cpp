#include "velaryon/logic_pages/state_channel_page/StateChannelsPageViewModelFactory.hpp"

#include <utility>

#include "velaryon/data_reader_interface/state_data_reader/IStateChannelReader.hpp"
#include "state_channel_page/StateChannelsPageViewModel.hpp"

namespace velaryon::logic_pages::state_channel_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

StateChannelsPageViewModelFactory::StateChannelsPageViewModelFactory(
    std::shared_ptr<IStateChannelPresenter> stateChannelPresenter)
    : m_stateChannelPresenter(std::move(stateChannelPresenter))
{
}

bool StateChannelsPageViewModelFactory::isRelevantFor(const ILogicWidget& logicWidget) const
{
    return dynamic_cast<const velaryon::data_reader_interface::state_data_reader::IStateChannelReader*>(&logicWidget) != nullptr;
}

Result<QPointer<BasePageViewModel>, QString>
StateChannelsPageViewModelFactory::createViewModel(ILogicWidget& logicWidget, QObject* parent) const
{
    auto* logicObject = dynamic_cast<QObject*>(&logicWidget);
    if (logicObject == nullptr) {
        return Result<QPointer<BasePageViewModel>, QString>(
            velaryon::core::err_tag, QObject::tr("L'afficheur édité n'est pas un QObject."));
    }
    // Possédé par le parent Qt fourni.
    QPointer<BasePageViewModel> page = new StateChannelsPageViewModel(m_stateChannelPresenter, *logicObject, parent);
    return Result<QPointer<BasePageViewModel>, QString>(velaryon::core::ok_tag, page);
}

} // namespace velaryon::logic_pages::state_channel_page
