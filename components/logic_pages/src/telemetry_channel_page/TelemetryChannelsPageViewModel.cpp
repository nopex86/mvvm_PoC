#include "telemetry_channel_page/TelemetryChannelsPageViewModel.hpp"

#include <utility>

namespace velaryon::logic_pages::telemetry_channel_page {

using velaryon::core::Result;
using velaryon::data_interface::telemetry_data::TelemetryChannel;

TelemetryChannelsPageViewModel::TelemetryChannelsPageViewModel(
    std::shared_ptr<ITelemetryChannelPresenter> telemetryChannelPresenter, QObject& logicWidget, QObject* parent)
    : BasePageViewModel(parent)
    , m_telemetryChannelPresenter(std::move(telemetryChannelPresenter))
    , m_logicWidget(&logicWidget)
{
    load();
}

QString TelemetryChannelsPageViewModel::title() const
{
    return QStringLiteral("Telemetry Ch");
}

TelemetryChannelsPageViewModel::ITelemetryChannelReader* TelemetryChannelsPageViewModel::reader() const
{
    return dynamic_cast<ITelemetryChannelReader*>(m_logicWidget.data());
}

void TelemetryChannelsPageViewModel::load()
{
    m_channelParameters.clear();
    m_sourceOptions.clear();

    ITelemetryChannelReader* channelReader = reader();
    if (channelReader == nullptr) {
        emit errorOccurred(tr("L'afficheur édité n'existe plus ou ne lit pas de télémétrie."));
        return;
    }
    Result<std::vector<TelemetryChannelParameters>, std::string> parameters{
        channelReader->getTelemetryChannelParameters()};
    if (parameters.is_err()) {
        emit errorOccurred(QString::fromStdString(parameters.unwrap_err()));
        return;
    }
    m_channelParameters = parameters.unwrap();

    m_sourceOptions.push_back({0, tr("— non assigné —")});
    if (m_telemetryChannelPresenter) {
        Result<std::vector<std::uint64_t>, std::string> ids{m_telemetryChannelPresenter->getAllTelemetryChannelIds()};
        if (ids.is_ok()) {
            for (const std::uint64_t id : ids.unwrap()) {
                Result<TelemetryChannel, std::string> channel{m_telemetryChannelPresenter->getTelemetryChannel(id)};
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

const std::vector<TelemetryChannelsPageViewModel::TelemetryChannelParameters>&
TelemetryChannelsPageViewModel::channelParameters() const
{
    return m_channelParameters;
}

const std::vector<TelemetryChannelsPageViewModel::SourceChannelOption>&
TelemetryChannelsPageViewModel::sourceOptions() const
{
    return m_sourceOptions;
}

TelemetryChannelsPageViewModel::TelemetryChannelParameters*
TelemetryChannelsPageViewModel::find(std::uint64_t displayChannelId)
{
    for (TelemetryChannelParameters& parameters : m_channelParameters) {
        if (parameters.displayChannelId == displayChannelId) {
            return &parameters;
        }
    }
    return nullptr;
}

void TelemetryChannelsPageViewModel::setSourceChannel(std::uint64_t displayChannelId, std::uint64_t sourceChannelId)
{
    if (TelemetryChannelParameters* parameters = find(displayChannelId)) {
        parameters->sourceChannelId = sourceChannelId;
    }
}

void TelemetryChannelsPageViewModel::setRounding(std::uint64_t displayChannelId, std::uint8_t decimals)
{
    if (TelemetryChannelParameters* parameters = find(displayChannelId)) {
        parameters->rounding = decimals;
    }
}

Result<bool, QString> TelemetryChannelsPageViewModel::apply()
{
    ITelemetryChannelReader* channelReader = reader();
    if (channelReader == nullptr) {
        return Result<bool, QString>(velaryon::core::err_tag, tr("L'afficheur édité n'existe plus."));
    }
    for (const TelemetryChannelParameters& parameters : m_channelParameters) {
        Result<bool, std::string> applied{channelReader->setTelemetryChannelParameters(parameters)};
        if (applied.is_err()) {
            return Result<bool, QString>(velaryon::core::err_tag, QString::fromStdString(applied.unwrap_err()));
        }
    }
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::logic_pages::telemetry_channel_page
