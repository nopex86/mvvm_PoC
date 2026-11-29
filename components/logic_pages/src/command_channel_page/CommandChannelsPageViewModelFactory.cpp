#include "velaryon/logic_pages/command_channel_page/CommandChannelsPageViewModelFactory.hpp"

#include <utility>

#include "velaryon/data_reader_interface/state_data_reader/ICommandEmitter.hpp"
#include "command_channel_page/CommandChannelsPageViewModel.hpp"

namespace velaryon::logic_pages::command_channel_page {

using velaryon::core::Result;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;

CommandChannelsPageViewModelFactory::CommandChannelsPageViewModelFactory(
    std::shared_ptr<IStateChannelPresenter> stateChannelPresenter)
    : m_stateChannelPresenter(std::move(stateChannelPresenter))
{
}

bool CommandChannelsPageViewModelFactory::isRelevantFor(const ILogicWidget& logicWidget) const
{
    return dynamic_cast<const velaryon::data_reader_interface::state_data_reader::ICommandEmitter*>(&logicWidget) != nullptr;
}

Result<QPointer<BasePageViewModel>, QString>
CommandChannelsPageViewModelFactory::createViewModel(ILogicWidget& logicWidget, QObject* parent) const
{
    auto* logicObject = dynamic_cast<QObject*>(&logicWidget);
    if (logicObject == nullptr) {
        return Result<QPointer<BasePageViewModel>, QString>(
            velaryon::core::err_tag, QObject::tr("L'afficheur édité n'est pas un QObject."));
    }
    // Possédé par le parent Qt fourni.
    QPointer<BasePageViewModel> page = new CommandChannelsPageViewModel(m_stateChannelPresenter, *logicObject, parent);
    return Result<QPointer<BasePageViewModel>, QString>(velaryon::core::ok_tag, page);
}

} // namespace velaryon::logic_pages::command_channel_page
