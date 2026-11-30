#include "velaryon/valve_control_widget/ValveControlWidgetViewModel.hpp"

#include <algorithm>
#include <utility>

#include <QtDebug>

namespace velaryon::valve_control_widget {

using velaryon::core::Result;
using velaryon::data_interface::state_data::State;
using velaryon::data_interface::state_data::StateChannel;
using velaryon::data_interface::state_data::StateValue;
using velaryon::data_interface::telemetry_data::Telemetry;
using velaryon::data_interface::telemetry_data::TelemetryChannel;

namespace {

const QString kMissing = QStringLiteral("--");

/// Met à jour l'entrée de même clé ; Err si elle n'existe pas (aucune création).
template <typename T, typename Key>
Result<bool, std::string> updateByKey(std::vector<T>& entries, const T& parameters, Key key,
                                      const char* unknownMessage)
{
    const auto it = std::find_if(entries.begin(), entries.end(),
                                 [&](const T& entry) { return key(entry) == key(parameters); });
    if (it == entries.end()) {
        return Result<bool, std::string>(velaryon::core::err_tag, std::string(unknownMessage));
    }
    *it = parameters;
    return Result<bool, std::string>(velaryon::core::ok_tag, true);
}

template <typename T>
Result<std::vector<T>, std::string> okList(const std::vector<T>& entries)
{
    return Result<std::vector<T>, std::string>(velaryon::core::ok_tag, entries);
}

} // namespace

ValveControlWidgetViewModel::ValveControlWidgetViewModel(
    std::shared_ptr<ITelemetryChannelPresenter> telemetryPresenter,
    std::shared_ptr<IStateChannelPresenter> statePresenter, QTimer& refreshTimer,
    const ValveControlWidgetChannelDefaults& defaults, QObject* parent)
    : QObject(parent)
    , m_telemetryPresenter(std::move(telemetryPresenter))
    , m_statePresenter(std::move(statePresenter))
    , m_refreshTimer(&refreshTimer)
{
    constexpr std::uint8_t kDefaultRounding = 1;
    m_telemetryChannels = {
        {UPSTREAM_CHANNEL, "Amont", defaults.upstreamPressureChannelId, kDefaultRounding},
        {DOWNSTREAM_CHANNEL, "Aval", defaults.downstreamPressureChannelId, kDefaultRounding},
    };
    m_stateChannels = {{POSITION_CHANNEL, "Position", defaults.positionChannelId}};
    m_commands = {
        {OPEN_COMMAND, "Ouvrir", defaults.positionChannelId, defaults.openValueId},
        {CLOSE_COMMAND, "Fermer", defaults.positionChannelId, defaults.closedValueId},
    };
    m_displayStateChannels = {{TEST_CHANNEL, "Essai", defaults.testChannelId}};
    m_displayStateValues = {
        {LOCKED_ARMED_STATE, TEST_CHANNEL, "Bloqué (armé)", defaults.armedValueId},
        {LOCKED_FIRE_STATE, TEST_CHANNEL, "Bloqué (tir)", defaults.fireValueId},
    };
    regenerateStateValueColors();

    connect(&refreshTimer, &QTimer::timeout, this, &ValveControlWidgetViewModel::refresh);
    m_presentation = computePresentation();
}

const ValveControlWidgetPresentation& ValveControlWidgetViewModel::presentation() const
{
    return m_presentation;
}

// -- rafraîchissement --------------------------------------------------------

void ValveControlWidgetViewModel::refresh()
{
    ValveControlWidgetPresentation updated = computePresentation();
    if (updated == m_presentation) {
        return;
    }
    m_presentation = std::move(updated);
    emit presentationChanged();
}

std::optional<std::uint64_t> ValveControlWidgetViewModel::latestStateValueId(std::uint64_t stateChannelId) const
{
    if (stateChannelId == 0 || !m_statePresenter) {
        return std::nullopt;
    }
    Result<State, std::string> state{m_statePresenter->getLatestState(stateChannelId)};
    if (state.is_err()) {
        return std::nullopt;
    }
    return state.unwrap().stateValueId;
}

std::optional<double> ValveControlWidgetViewModel::latestTelemetryValue(std::uint64_t telemetryChannelId) const
{
    if (telemetryChannelId == 0 || !m_telemetryPresenter) {
        return std::nullopt;
    }
    Result<Telemetry, std::string> telemetry{m_telemetryPresenter->getLatestTelemetry(telemetryChannelId)};
    if (telemetry.is_err()) {
        return std::nullopt;
    }
    return telemetry.unwrap().value;
}

const ValveControlWidgetViewModel::CommandChannelParameters*
ValveControlWidgetViewModel::proposedCommand(std::optional<std::uint64_t> positionValueId) const
{
    if (!positionValueId) {
        return nullptr;
    }
    // Le bouton propose l'action contraire de la position actuelle : la
    // première commande qui ne demande pas la valeur déjà atteinte.
    for (const CommandChannelParameters& command : m_commands) {
        if (command.sourceChannelId != 0 && command.commandedStateValueId != 0 &&
            command.commandedStateValueId != *positionValueId) {
            return &command;
        }
    }
    return nullptr;
}

ValveControlWidgetPresentation ValveControlWidgetViewModel::computePresentation() const
{
    ValveControlWidgetPresentation presentation;
    presentation.stateColor = QString::fromLatin1(DEFAULT_STATE_COLOR);

    // Position : titre, texte et couleur.
    const std::uint64_t positionChannel = m_stateChannels.front().sourceChannelId;
    presentation.title = kMissing;
    if (positionChannel != 0 && m_statePresenter) {
        Result<StateChannel, std::string> channel{m_statePresenter->getStateChannel(positionChannel)};
        if (channel.is_ok()) {
            presentation.title = QString::fromStdString(channel.unwrap().key);
        }
    }
    const std::optional<std::uint64_t> positionValueId{latestStateValueId(positionChannel)};
    presentation.stateText = kMissing;
    if (positionValueId && m_statePresenter) {
        Result<StateValue, std::string> value{m_statePresenter->getStateValue(*positionValueId)};
        if (value.is_ok()) {
            presentation.stateText = QString::fromStdString(value.unwrap().label);
        }
        for (const StateValueParameters& color : m_stateValueColors) {
            if (color.stateValueId == *positionValueId && !color.color.empty()) {
                presentation.stateColor = QString::fromStdString(color.color);
            }
        }
    }

    // Différentiel de pression.
    const TelemetryChannelParameters& upstream{m_telemetryChannels[0]};
    const TelemetryChannelParameters& downstream{m_telemetryChannels[1]};
    const std::optional<double> upstreamValue{latestTelemetryValue(upstream.sourceChannelId)};
    const std::optional<double> downstreamValue{latestTelemetryValue(downstream.sourceChannelId)};
    QString unit = QStringLiteral("bar");
    if (upstream.sourceChannelId != 0 && m_telemetryPresenter) {
        Result<TelemetryChannel, std::string> channel{
            m_telemetryPresenter->getTelemetryChannel(upstream.sourceChannelId)};
        if (channel.is_ok() && !channel.unwrap().unit.empty()) {
            unit = QString::fromStdString(channel.unwrap().unit);
        }
    }
    if (upstreamValue && downstreamValue) {
        const int decimals = std::max(upstream.rounding, downstream.rounding);
        presentation.pressureDeltaText = QStringLiteral("ΔP : %1 %2")
                                             .arg(QString::number(*upstreamValue - *downstreamValue, 'f', decimals),
                                                  unit);
    } else {
        presentation.pressureDeltaText = QStringLiteral("ΔP : %1 %2").arg(kMissing, unit);
    }

    // Verrouillage par l'état de l'essai.
    const std::optional<std::uint64_t> testValueId{latestStateValueId(m_displayStateChannels.front().sourceChannelId)};
    if (testValueId) {
        for (const DisplayStateValueParameters& lockState : m_displayStateValues) {
            if (lockState.stateValueId != 0 && lockState.stateValueId == *testValueId) {
                presentation.locked = true;
            }
        }
    }

    // Bouton de commande.
    const CommandChannelParameters* command = proposedCommand(positionValueId);
    presentation.commandText = command != nullptr ? QString::fromStdString(command->label) : kMissing;
    presentation.commandEnabled = command != nullptr && !presentation.locked;
    return presentation;
}

void ValveControlWidgetViewModel::requestCommand()
{
    const CommandChannelParameters* command = proposedCommand(latestStateValueId(m_stateChannels.front().sourceChannelId));
    if (command == nullptr || m_presentation.locked) {
        return;
    }
    qInfo().noquote() << QStringLiteral("Commande « %1 » : canal %2 -> valeur %3 (envoi au banc non disponible)")
                             .arg(QString::fromStdString(command->label))
                             .arg(command->sourceChannelId)
                             .arg(command->commandedStateValueId);
}

void ValveControlWidgetViewModel::regenerateStateValueColors()
{
    m_stateValueColors.clear();
    const std::uint64_t positionChannel = m_stateChannels.front().sourceChannelId;
    if (positionChannel == 0 || !m_statePresenter) {
        return;
    }
    Result<std::vector<std::uint64_t>, std::string> valueIds{m_statePresenter->getStateValueIds(positionChannel)};
    if (valueIds.is_err()) {
        return;
    }
    for (const std::uint64_t valueId : valueIds.unwrap()) {
        m_stateValueColors.push_back({valueId, DEFAULT_STATE_COLOR});
    }
}

// -- ITelemetryChannelReader --------------------------------------------------

Result<std::vector<ValveControlWidgetViewModel::TelemetryChannelParameters>, std::string>
ValveControlWidgetViewModel::getTelemetryChannelParameters() const
{
    return okList(m_telemetryChannels);
}

Result<bool, std::string>
ValveControlWidgetViewModel::setTelemetryChannelParameters(const TelemetryChannelParameters& parameters)
{
    Result<bool, std::string> updated{updateByKey(m_telemetryChannels, parameters,
                               [](const TelemetryChannelParameters& p) { return p.displayChannelId; },
                               "Canal de télémétrie de la vanne inconnu.")};
    refresh();
    return updated;
}

// -- IStateChannelReader -------------------------------------------------------

Result<std::vector<ValveControlWidgetViewModel::StateChannelParameters>, std::string>
ValveControlWidgetViewModel::getStateChannelParameters() const
{
    return okList(m_stateChannels);
}

Result<bool, std::string>
ValveControlWidgetViewModel::setStateChannelParameters(const StateChannelParameters& parameters)
{
    const std::uint64_t previousSource = m_stateChannels.front().sourceChannelId;
    Result<bool, std::string> updated{updateByKey(m_stateChannels, parameters,
                               [](const StateChannelParameters& p) { return p.displayChannelId; },
                               "Canal d'état de la vanne inconnu.")};
    if (updated.is_ok() && m_stateChannels.front().sourceChannelId != previousSource) {
        // Nouveau canal source : nouvelles valeurs, couleurs par défaut.
        regenerateStateValueColors();
    }
    refresh();
    return updated;
}

Result<std::vector<ValveControlWidgetViewModel::StateValueParameters>, std::string>
ValveControlWidgetViewModel::getStateValueParameters() const
{
    return okList(m_stateValueColors);
}

Result<bool, std::string>
ValveControlWidgetViewModel::setStateValueParameters(const StateValueParameters& parameters)
{
    Result<bool, std::string> updated{updateByKey(m_stateValueColors, parameters,
                               [](const StateValueParameters& p) { return p.stateValueId; },
                               "Valeur d'état inconnue pour cette vanne.")};
    refresh();
    return updated;
}

// -- ICommandEmitter -----------------------------------------------------------

Result<std::vector<ValveControlWidgetViewModel::CommandChannelParameters>, std::string>
ValveControlWidgetViewModel::getCommandChannelParameters() const
{
    return okList(m_commands);
}

Result<bool, std::string>
ValveControlWidgetViewModel::setCommandChannelParameters(const CommandChannelParameters& parameters)
{
    Result<bool, std::string> updated{updateByKey(m_commands, parameters,
                               [](const CommandChannelParameters& p) { return p.commandChannelId; },
                               "Commande de la vanne inconnue.")};
    refresh();
    return updated;
}

// -- IStateDisplay -------------------------------------------------------------

Result<std::vector<ValveControlWidgetViewModel::DisplayStateChannelParameters>, std::string>
ValveControlWidgetViewModel::getDisplayStateChannelParameters() const
{
    return okList(m_displayStateChannels);
}

Result<bool, std::string>
ValveControlWidgetViewModel::setDisplayStateChannelParameters(const DisplayStateChannelParameters& parameters)
{
    Result<bool, std::string> updated{updateByKey(m_displayStateChannels, parameters,
                               [](const DisplayStateChannelParameters& p) { return p.displayChannelId; },
                               "Canal d'état d'afficheur inconnu.")};
    refresh();
    return updated;
}

Result<std::vector<ValveControlWidgetViewModel::DisplayStateValueParameters>, std::string>
ValveControlWidgetViewModel::getDisplayStateValueParameters() const
{
    return okList(m_displayStateValues);
}

Result<bool, std::string>
ValveControlWidgetViewModel::setDisplayStateValueParameters(const DisplayStateValueParameters& parameters)
{
    Result<bool, std::string> updated{updateByKey(m_displayStateValues, parameters,
                               [](const DisplayStateValueParameters& p) { return p.displayStateValueId; },
                               "État d'afficheur inconnu.")};
    refresh();
    return updated;
}

} // namespace velaryon::valve_control_widget
