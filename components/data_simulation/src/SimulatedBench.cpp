#include "velaryon/data_simulation/SimulatedBench.hpp"

#include "velaryon/data_simulation/SimulatedStateChannelPresenter.hpp"
#include "velaryon/data_simulation/SimulatedTelemetryChannelPresenter.hpp"
#include "velaryon/data_simulation/TestBenchScenario.hpp"

namespace velaryon::data_simulation {

namespace {

/// Source unique : le banc simulé.
constexpr std::uint64_t kSimulatedSourceId = 1;

} // namespace

BenchConfiguration defaultBenchConfiguration()
{
    using namespace bench_channel;
    BenchConfiguration configuration;
    configuration.telemetryChannels = {
        {PS01, kSimulatedSourceId, "PS01", "Pression réservoir LOX", "bar", "Réservoir d'oxygène liquide"},
        {PS02, kSimulatedSourceId, "PS02", "Pression réservoir carburant", "bar", "Réservoir de carburant"},
        {PS03, kSimulatedSourceId, "PS03", "Pression injecteur LOX", "bar", "Aval de la vanne SV01"},
        {PS04, kSimulatedSourceId, "PS04", "Pression injecteur carburant", "bar", "Aval de la vanne SV02"},
        {PS05, kSimulatedSourceId, "PS05", "Pression chambre", "bar", "Chambre de combustion"},
    };
    configuration.stateChannels = {
        {SV01, kSimulatedSourceId, "SV01", "Vanne LOX principale", ""},
        {SV02, kSimulatedSourceId, "SV02", "Vanne carburant principale", ""},
        {SV03, kSimulatedSourceId, "SV03", "Vanne d'allumeur", ""},
        {SV04, kSimulatedSourceId, "SV04", "Vanne de purge", ""},
        {TEST, kSimulatedSourceId, "TEST", "État de l'essai", "Séquence de l'essai"},
    };
    std::uint64_t nextId = 1;
    for (const std::uint64_t valve : {SV01, SV02, SV03, SV04}) {
        configuration.stateValues.push_back({nextId++, valve, TestBenchScenario::VALVE_CLOSED, "FERMÉE"});
        configuration.stateValues.push_back({nextId++, valve, TestBenchScenario::VALVE_OPEN, "OUVERTE"});
    }
    configuration.stateValues.push_back({nextId++, TEST, TestBenchScenario::TEST_STANDBY, "STANDBY"});
    configuration.stateValues.push_back({nextId++, TEST, TestBenchScenario::TEST_ARMED, "ARMED"});
    configuration.stateValues.push_back({nextId++, TEST, TestBenchScenario::TEST_FIRE, "FIRE"});
    configuration.stateValues.push_back({nextId++, TEST, TestBenchScenario::TEST_SAFING, "SAFING"});
    configuration.stateValues.push_back({nextId++, TEST, TestBenchScenario::TEST_ABORT, "ABORT"});
    return configuration;
}

SimulatedBench startSimulatedBench(const BenchConfiguration& configuration)
{
    const std::chrono::steady_clock::time_point epoch{std::chrono::steady_clock::now()};
    const auto scenario = std::make_shared<const TestBenchScenario>();

    auto telemetryPresenter = std::make_shared<SimulatedTelemetryChannelPresenter>(
        configuration.telemetryChannels,
        [scenario](const SimulatedTelemetryChannelPresenter::TelemetryChannel& channel, double time) {
            return scenario->pressureAt(channel.key, time);
        },
        configuration.emissionPeriod, epoch);
    auto statePresenter = std::make_shared<SimulatedStateChannelPresenter>(
        configuration.stateChannels, configuration.stateValues,
        [scenario](const SimulatedStateChannelPresenter::StateChannel& channel, double time) {
            return scenario->stateCodeAt(channel.key, time);
        },
        configuration.emissionPeriod, epoch);
    telemetryPresenter->start();
    statePresenter->start();

    return SimulatedBench{std::move(telemetryPresenter), std::move(statePresenter)};
}

std::uint64_t stateValueIdOf(const std::vector<velaryon::data_interface::state_data::StateValue>& values,
                             std::uint64_t channelId, std::uint8_t code)
{
    for (const data_interface::state_data::StateValue& value : values) {
        if (value.channelId == channelId && value.valueCode == code) {
            return value.id;
        }
    }
    return 0;
}

} // namespace velaryon::data_simulation
