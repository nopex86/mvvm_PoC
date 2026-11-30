#include "state_channel_page/StateChannelsPageViewModel.hpp"

#include <utility>

namespace velaryon::logic_pages::state_channel_page {

using velaryon::core::Result;
using velaryon::data_interface::state_data::StateChannel;
using velaryon::data_interface::state_data::StateValue;

StateChannelsPageViewModel::StateChannelsPageViewModel(std::shared_ptr<IStateChannelPresenter> stateChannelPresenter,
                                                       QObject& logicWidget, QObject* parent)
    : BasePageViewModel(parent)
    , m_stateChannelPresenter(std::move(stateChannelPresenter))
    , m_logicWidget(&logicWidget)
{
    load();
}

QString StateChannelsPageViewModel::title() const
{
    return QStringLiteral("State Ch");
}

StateChannelsPageViewModel::IStateChannelReader* StateChannelsPageViewModel::reader() const
{
    return dynamic_cast<IStateChannelReader*>(m_logicWidget.data());
}

void StateChannelsPageViewModel::load()
{
    m_channelParameters.clear();
    m_colors.clear();
    m_sourceOptions.clear();

    IStateChannelReader* channelReader = reader();
    if (channelReader == nullptr) {
        emit errorOccurred(tr("L'afficheur édité n'existe plus ou ne lit pas d'états."));
        return;
    }
    Result<std::vector<StateChannelParameters>, std::string> channels{channelReader->getStateChannelParameters()};
    if (channels.is_err()) {
        emit errorOccurred(QString::fromStdString(channels.unwrap_err()));
        return;
    }
    m_channelParameters = channels.unwrap();
    Result<std::vector<StateValueParameters>, std::string> colors{channelReader->getStateValueParameters()};
    if (colors.is_ok()) {
        m_colors = colors.unwrap();
    }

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

const std::vector<StateChannelsPageViewModel::StateChannelParameters>&
StateChannelsPageViewModel::channelParameters() const
{
    return m_channelParameters;
}

const std::vector<StateChannelsPageViewModel::SourceChannelOption>& StateChannelsPageViewModel::sourceOptions() const
{
    return m_sourceOptions;
}

std::vector<StateValueRow> StateChannelsPageViewModel::stateValueRows(std::uint64_t displayChannelId) const
{
    std::vector<StateValueRow> rows;
    std::uint64_t sourceChannelId = 0;
    for (const StateChannelParameters& parameters : m_channelParameters) {
        if (parameters.displayChannelId == displayChannelId) {
            sourceChannelId = parameters.sourceChannelId;
        }
    }
    if (sourceChannelId == 0 || !m_stateChannelPresenter) {
        return rows;
    }
    Result<std::vector<std::uint64_t>, std::string> valueIds{
        m_stateChannelPresenter->getStateValueIds(sourceChannelId)};
    if (valueIds.is_err()) {
        return rows;
    }
    for (const std::uint64_t valueId : valueIds.unwrap()) {
        StateValueRow row;
        row.stateValueId = valueId;
        Result<StateValue, std::string> value{m_stateChannelPresenter->getStateValue(valueId)};
        row.label = value.is_ok() ? QString::fromStdString(value.unwrap().label) : QString::number(valueId);
        row.color = QString::fromLatin1(DEFAULT_COLOR);
        for (const StateValueParameters& color : m_colors) {
            if (color.stateValueId == valueId && !color.color.empty()) {
                row.color = QString::fromStdString(color.color);
            }
        }
        rows.push_back(row);
    }
    return rows;
}

void StateChannelsPageViewModel::setSourceChannel(std::uint64_t displayChannelId, std::uint64_t sourceChannelId)
{
    for (StateChannelParameters& parameters : m_channelParameters) {
        if (parameters.displayChannelId == displayChannelId && parameters.sourceChannelId != sourceChannelId) {
            parameters.sourceChannelId = sourceChannelId;
            emit presentationChanged();
        }
    }
}

void StateChannelsPageViewModel::setStateValueColor(std::uint64_t stateValueId, const QString& color)
{
    for (StateValueParameters& entry : m_colors) {
        if (entry.stateValueId == stateValueId) {
            entry.color = color.toStdString();
            return;
        }
    }
    m_colors.push_back({stateValueId, color.toStdString()});  // copie locale uniquement
}

Result<bool, QString> StateChannelsPageViewModel::apply()
{
    IStateChannelReader* channelReader = reader();
    if (channelReader == nullptr) {
        return Result<bool, QString>(velaryon::core::err_tag, tr("L'afficheur édité n'existe plus."));
    }
    // D'abord les canaux : l'afficheur peut alors régénérer ses couleurs...
    for (const StateChannelParameters& parameters : m_channelParameters) {
        Result<bool, std::string> applied{channelReader->setStateChannelParameters(parameters)};
        if (applied.is_err()) {
            return Result<bool, QString>(velaryon::core::err_tag, QString::fromStdString(applied.unwrap_err()));
        }
    }
    // ... puis les couleurs des valeurs affichées.
    for (const StateChannelParameters& parameters : m_channelParameters) {
        for (const StateValueRow& row : stateValueRows(parameters.displayChannelId)) {
            Result<bool, std::string> applied{
                channelReader->setStateValueParameters({row.stateValueId, row.color.toStdString()})};
            if (applied.is_err()) {
                return Result<bool, QString>(velaryon::core::err_tag, QString::fromStdString(applied.unwrap_err()));
            }
        }
    }
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::logic_pages::state_channel_page
