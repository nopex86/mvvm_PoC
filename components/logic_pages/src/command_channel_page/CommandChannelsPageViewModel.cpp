#include "command_channel_page/CommandChannelsPageViewModel.hpp"

#include <utility>

namespace velaryon::logic_pages::command_channel_page {

using velaryon::core::Result;
using velaryon::data_interface::state_data::StateChannel;

CommandChannelsPageViewModel::CommandChannelsPageViewModel(
    std::shared_ptr<IStateChannelPresenter> stateChannelPresenter, QObject& logicWidget, QObject* parent)
    : BasePageViewModel(parent)
    , m_stateChannelPresenter(std::move(stateChannelPresenter))
    , m_logicWidget(&logicWidget)
{
    load();
}

QString CommandChannelsPageViewModel::title() const
{
    return QStringLiteral("Command Ch");
}

CommandChannelsPageViewModel::ICommandEmitter* CommandChannelsPageViewModel::emitter() const
{
    return dynamic_cast<ICommandEmitter*>(m_logicWidget.data());
}

void CommandChannelsPageViewModel::load()
{
    m_commandParameters.clear();
    m_sourceOptions.clear();

    ICommandEmitter* commandEmitter = emitter();
    if (commandEmitter == nullptr) {
        emit errorOccurred(tr("L'afficheur édité n'existe plus ou n'émet pas de commande."));
        return;
    }
    Result<std::vector<CommandChannelParameters>, std::string> commands{commandEmitter->getCommandChannelParameters()};
    if (commands.is_err()) {
        emit errorOccurred(QString::fromStdString(commands.unwrap_err()));
        return;
    }
    m_commandParameters = commands.unwrap();

    m_sourceOptions.push_back({0, tr("— non assigné —")});
    if (m_stateChannelPresenter) {
        Result<std::vector<std::uint64_t>, std::string> ids{m_stateChannelPresenter->getAllStateChannelIds()};
        if (ids.is_ok()) {
            for (const std::uint64_t id : ids.unwrap()) {
                Result<StateChannel, std::string> channel{m_stateChannelPresenter->getStateChannel(id)};
                if (channel.is_ok()) {
                    m_sourceOptions.push_back({id, QStringLiteral("%1 — %2").arg(
                                                       QString::fromStdString(channel.unwrap().key),
                                                       QString::fromStdString(channel.unwrap().label))});
                }
            }
        }
    }
    emit presentationChanged();
}

const std::vector<CommandChannelsPageViewModel::CommandChannelParameters>&
CommandChannelsPageViewModel::commandParameters() const
{
    return m_commandParameters;
}

const std::vector<CommandChannelsPageViewModel::SourceChannelOption>&
CommandChannelsPageViewModel::sourceOptions() const
{
    return m_sourceOptions;
}

std::vector<CommandChannelsPageViewModel::StateValueOption>
CommandChannelsPageViewModel::stateValueOptions(std::uint64_t sourceChannelId) const
{
    return page_components::stateValueOptions(m_stateChannelPresenter.get(), sourceChannelId);
}

CommandChannelsPageViewModel::CommandChannelParameters*
CommandChannelsPageViewModel::find(std::uint64_t commandChannelId)
{
    for (CommandChannelParameters& parameters : m_commandParameters) {
        if (parameters.commandChannelId == commandChannelId) {
            return &parameters;
        }
    }
    return nullptr;
}

void CommandChannelsPageViewModel::setSourceChannel(std::uint64_t commandChannelId, std::uint64_t sourceChannelId)
{
    CommandChannelParameters* parameters = find(commandChannelId);
    if (parameters == nullptr || parameters->sourceChannelId == sourceChannelId) {
        return;
    }
    parameters->sourceChannelId = sourceChannelId;
    parameters->commandedStateValueId = 0;  // valeur de l'ancien canal
    emit presentationChanged();
}

void CommandChannelsPageViewModel::setCommandedState(std::uint64_t commandChannelId, std::uint64_t stateValueId)
{
    if (CommandChannelParameters* parameters = find(commandChannelId)) {
        parameters->commandedStateValueId = stateValueId;
    }
}

Result<bool, QString> CommandChannelsPageViewModel::apply()
{
    ICommandEmitter* commandEmitter = emitter();
    if (commandEmitter == nullptr) {
        return Result<bool, QString>(velaryon::core::err_tag, tr("L'afficheur édité n'existe plus."));
    }
    for (const CommandChannelParameters& parameters : m_commandParameters) {
        Result<bool, std::string> applied{commandEmitter->setCommandChannelParameters(parameters)};
        if (applied.is_err()) {
            return Result<bool, QString>(velaryon::core::err_tag, QString::fromStdString(applied.unwrap_err()));
        }
    }
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::logic_pages::command_channel_page
