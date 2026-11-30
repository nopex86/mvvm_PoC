#include "display_state_page/DisplayStatePageViewModel.hpp"

#include <utility>

namespace velaryon::logic_pages::display_state_page {

using velaryon::core::Result;
using velaryon::data_interface::state_data::StateChannel;

DisplayStatePageViewModel::DisplayStatePageViewModel(std::shared_ptr<IStateChannelPresenter> stateChannelPresenter,
                                                     QObject& logicWidget, QObject* parent)
    : BasePageViewModel(parent)
    , m_stateChannelPresenter(std::move(stateChannelPresenter))
    , m_logicWidget(&logicWidget)
{
    load();
}

QString DisplayStatePageViewModel::title() const
{
    return QStringLiteral("Display State Ch");
}

DisplayStatePageViewModel::IStateDisplay* DisplayStatePageViewModel::stateDisplay() const
{
    return dynamic_cast<IStateDisplay*>(m_logicWidget.data());
}

void DisplayStatePageViewModel::load()
{
    m_channelParameters.clear();
    m_valueParameters.clear();
    m_sourceOptions.clear();

    IStateDisplay* display = stateDisplay();
    if (display == nullptr) {
        emit errorOccurred(tr("L'afficheur édité n'existe plus ou n'a pas d'état propre."));
        return;
    }
    Result<std::vector<DisplayStateChannelParameters>, std::string> channels{
        display->getDisplayStateChannelParameters()};
    if (channels.is_err()) {
        emit errorOccurred(QString::fromStdString(channels.unwrap_err()));
        return;
    }
    m_channelParameters = channels.unwrap();
    Result<std::vector<DisplayStateValueParameters>, std::string> values{display->getDisplayStateValueParameters()};
    if (values.is_err()) {
        emit errorOccurred(QString::fromStdString(values.unwrap_err()));
        return;
    }
    m_valueParameters = values.unwrap();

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

const std::vector<DisplayStatePageViewModel::DisplayStateChannelParameters>&
DisplayStatePageViewModel::channelParameters() const
{
    return m_channelParameters;
}

std::vector<DisplayStatePageViewModel::DisplayStateValueParameters>
DisplayStatePageViewModel::valueParameters(std::uint64_t displayChannelId) const
{
    std::vector<DisplayStateValueParameters> values;
    for (const DisplayStateValueParameters& value : m_valueParameters) {
        if (value.displayChannelId == displayChannelId) {
            values.push_back(value);
        }
    }
    return values;
}

const std::vector<DisplayStatePageViewModel::SourceChannelOption>& DisplayStatePageViewModel::sourceOptions() const
{
    return m_sourceOptions;
}

std::vector<DisplayStatePageViewModel::StateValueOption>
DisplayStatePageViewModel::stateValueOptions(std::uint64_t sourceChannelId) const
{
    return page_components::stateValueOptions(m_stateChannelPresenter.get(), sourceChannelId);
}

void DisplayStatePageViewModel::setSourceChannel(std::uint64_t displayChannelId, std::uint64_t sourceChannelId)
{
    bool changed = false;
    for (DisplayStateChannelParameters& channel : m_channelParameters) {
        if (channel.displayChannelId == displayChannelId && channel.sourceChannelId != sourceChannelId) {
            channel.sourceChannelId = sourceChannelId;
            changed = true;
        }
    }
    if (!changed) {
        return;
    }
    // Les valeurs choisies appartenaient à l'ancien canal source.
    for (DisplayStateValueParameters& value : m_valueParameters) {
        if (value.displayChannelId == displayChannelId) {
            value.stateValueId = 0;
        }
    }
    emit presentationChanged();
}

void DisplayStatePageViewModel::setDisplayStateValue(std::uint64_t displayStateValueId,
                                                     std::uint64_t sourceStateValueId)
{
    for (DisplayStateValueParameters& value : m_valueParameters) {
        if (value.displayStateValueId == displayStateValueId) {
            value.stateValueId = sourceStateValueId;
        }
    }
}

Result<bool, QString> DisplayStatePageViewModel::apply()
{
    IStateDisplay* display = stateDisplay();
    if (display == nullptr) {
        return Result<bool, QString>(velaryon::core::err_tag, tr("L'afficheur édité n'existe plus."));
    }
    for (const DisplayStateChannelParameters& channel : m_channelParameters) {
        Result<bool, std::string> applied{display->setDisplayStateChannelParameters(channel)};
        if (applied.is_err()) {
            return Result<bool, QString>(velaryon::core::err_tag, QString::fromStdString(applied.unwrap_err()));
        }
    }
    for (const DisplayStateValueParameters& value : m_valueParameters) {
        Result<bool, std::string> applied{display->setDisplayStateValueParameters(value)};
        if (applied.is_err()) {
            return Result<bool, QString>(velaryon::core::err_tag, QString::fromStdString(applied.unwrap_err()));
        }
    }
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::logic_pages::display_state_page
