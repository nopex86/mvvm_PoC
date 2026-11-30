// Tests des émetteurs de test et du scénario du banc (sans Qt).

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <thread>
#include <vector>

#include "velaryon/data_simulation/SimulatedBench.hpp"
#include "velaryon/data_simulation/SimulatedStateChannelPresenter.hpp"
#include "velaryon/data_simulation/SimulatedTelemetryChannelPresenter.hpp"
#include "velaryon/data_simulation/TestBenchScenario.hpp"

namespace {

int failures = 0;

void check(bool condition, const char* expression, int line)
{
    if (!condition) {
        std::printf("ÉCHEC ligne %d : %s\n", line, expression);
        ++failures;
    }
}

#define CHECK(...) check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __LINE__)

using velaryon::data_simulation::SimulatedStateChannelPresenter;
using velaryon::data_simulation::SimulatedTelemetryChannelPresenter;
using velaryon::data_simulation::TestBenchScenario;
using TelemetryChannel = SimulatedTelemetryChannelPresenter::TelemetryChannel;
using StateChannel = SimulatedStateChannelPresenter::StateChannel;
using StateValue = SimulatedStateChannelPresenter::StateValue;

constexpr std::uint64_t kSource = 1;

class CountingTelemetryObserver final : public SimulatedTelemetryChannelPresenter::ITelemetryChannelObserver {
public:
    void onTelemetryReceived(std::uint64_t, std::uint64_t) override { ++count; }
    std::atomic<int> count{0};
};

class CountingStateObserver final : public SimulatedStateChannelPresenter::IStateChannelObserver {
public:
    void onStateReceived(std::uint64_t, std::uint64_t) override { ++count; }
    std::atomic<int> count{0};
};

void testTelemetryPresenter()
{
    std::vector<TelemetryChannel> channels{
        {1001, kSource, "PS01", "Réservoir", "bar", ""},
        {1002, kSource, "PS02", "Réservoir", "bar", ""},
        {1003, 99, "XX01", "Autre source", "bar", ""},
    };
    SimulatedTelemetryChannelPresenter presenter(
        channels, [](const TelemetryChannel& channel, double time) { return time * 10.0 + channel.id; },
        std::chrono::milliseconds(500), std::chrono::steady_clock::now());

    auto observer = std::make_shared<CountingTelemetryObserver>();
    CHECK(presenter.addObserver(observer).is_ok());
    CHECK(presenter.addObserver(std::weak_ptr<CountingTelemetryObserver>()).is_err());

    CHECK(presenter.getLatestTelemetry(1001).is_err());  // aucun échantillon
    for (int i = 0; i < 25; ++i) {
        presenter.tick(i);
    }
    CHECK(observer->count == 25 * 3);

    const SimulatedTelemetryChannelPresenter::IdList ids{presenter.getTelemetryIds(1001).unwrap()};
    CHECK(ids.size() == SimulatedTelemetryChannelPresenter::RING_CAPACITY);
    for (std::size_t i = 1; i < ids.size(); ++i) {
        CHECK(ids[i] > ids[i - 1]);
    }
    CHECK(presenter.getTelemetry(1).is_err());  // écrasé
    const SimulatedTelemetryChannelPresenter::Telemetry oldest{presenter.getTelemetry(ids.front()).unwrap()};
    CHECK(oldest.telemetryChannelId == 1001);
    CHECK(oldest.timestamp == 5.0);

    const SimulatedTelemetryChannelPresenter::Telemetry latest{presenter.getLatestTelemetry(1002).unwrap()};
    CHECK(latest.timestamp == 24.0);
    CHECK(latest.value == 24.0 * 10.0 + 1002.0);

    CHECK(presenter.getTelemetryChannelIds(kSource).unwrap().size() == 2);
    CHECK(presenter.getTelemetryChannelIds(12345).unwrap().empty());
    CHECK(presenter.getAllTelemetryChannelIds().unwrap().size() == 3);  // toutes sources
    CHECK(presenter.getTelemetryChannel(1002).unwrap().key == "PS02");
    CHECK(presenter.getTelemetryChannel(9999).is_err());
    CHECK(presenter.getTelemetryIds(9999).is_err());
    CHECK(presenter.getTelemetryChannelConstraintIds(1001).unwrap().empty());
    CHECK(presenter.getCalibrationIds(1001).unwrap().empty());
    CHECK(presenter.getCalibrationIds(9999).is_err());
    CHECK(presenter.getTelemetryChannelConstraint(1).is_err());
    CHECK(presenter.getCalibration(1).is_err());

    // Observateur détruit : plus notifié, sans erreur.
    observer.reset();
    presenter.tick(25);
}

void testStatePresenter()
{
    std::vector<StateChannel> channels{{2001, kSource, "SV01", "Vanne", ""}};
    std::vector<StateValue> values{{1, 2001, 0, "FERMÉE"}, {2, 2001, 1, "OUVERTE"}};
    SimulatedStateChannelPresenter presenter(
        channels, values,
        [](const StateChannel&, double time) { return static_cast<std::uint8_t>(static_cast<int>(time) % 3); },
        std::chrono::milliseconds(500), std::chrono::steady_clock::now());

    auto observer = std::make_shared<CountingStateObserver>();
    CHECK(presenter.addObserver(observer).is_ok());

    for (int i = 0; i < 30; ++i) {
        presenter.tick(i);  // code 2 : aucune valeur d'état -> ignoré
    }
    CHECK(observer->count == 20);  // 30 ticks, 10 ignorés

    const SimulatedStateChannelPresenter::IdList ids{presenter.getStateIds(2001).unwrap()};
    CHECK(ids.size() == SimulatedStateChannelPresenter::RING_CAPACITY);
    const SimulatedStateChannelPresenter::State latest{presenter.getLatestState(2001).unwrap()};
    CHECK(latest.timestamp == 28.0);  // 29 % 3 == 2 est ignoré
    CHECK(latest.stateValueId == 2);
    CHECK(presenter.getStateValue(latest.stateValueId).unwrap().label == "OUVERTE");
    CHECK(presenter.getStateValueIds(2001).unwrap().size() == 2);
    CHECK(presenter.getAllStateChannelIds().unwrap().size() == 1);
    CHECK(presenter.getStateValueIds(9999).is_err());
    CHECK(presenter.getLatestState(9999).is_err());
    CHECK(presenter.getStateValue(99).is_err());
    CHECK(presenter.getState(ids.back()).unwrap().channelId == 2001);
}

void testEmitterThread()
{
    std::vector<TelemetryChannel> channels{{1001, kSource, "PS01", "Réservoir", "bar", ""}};
    SimulatedTelemetryChannelPresenter presenter(
        channels, [](const TelemetryChannel&, double) { return 1.0; }, std::chrono::milliseconds(50),
        std::chrono::steady_clock::now());
    presenter.start();
    presenter.start();  // sans effet
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    // Lecture concurrente pendant que le thread écrit.
    for (int i = 0; i < 100; ++i) {
        static_cast<void>(presenter.getTelemetryIds(1001));
    }
    presenter.stop();
    const std::size_t count{presenter.getTelemetryIds(1001).unwrap().size()};
    CHECK(count >= 3);
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    CHECK(presenter.getTelemetryIds(1001).unwrap().size() == count);  // plus d'émission
    presenter.stop();  // sans effet
}

void testScenario()
{
    const TestBenchScenario scenario;
    CHECK(scenario.stateCodeAt("TEST", 1.0) == TestBenchScenario::TEST_STANDBY);
    CHECK(scenario.stateCodeAt("TEST", 10.0) == TestBenchScenario::TEST_ARMED);
    CHECK(scenario.stateCodeAt("TEST", 15.0) == TestBenchScenario::TEST_FIRE);
    CHECK(scenario.stateCodeAt("TEST", 25.0) == TestBenchScenario::TEST_SAFING);
    CHECK(scenario.stateCodeAt("TEST", 29.0) == TestBenchScenario::TEST_STANDBY);
    CHECK(scenario.stateCodeAt("TEST", 45.0) == TestBenchScenario::TEST_FIRE);  // cycle suivant
    CHECK(scenario.stateCodeAt("SV01", 15.0) == TestBenchScenario::VALVE_OPEN);
    CHECK(scenario.stateCodeAt("SV01", 5.0) == TestBenchScenario::VALVE_CLOSED);
    CHECK(scenario.stateCodeAt("SV04", 25.0) == TestBenchScenario::VALVE_OPEN);
    CHECK(scenario.stateCodeAt("SV04", 15.0) == TestBenchScenario::VALVE_CLOSED);
    CHECK(scenario.stateCodeAt("INCONNU", 15.0) == 0);

    CHECK(scenario.pressureAt("PS05", 5.0) < 1.0);    // chambre au repos
    CHECK(scenario.pressureAt("PS05", 20.0) > 10.0);  // chambre en tir
    CHECK(scenario.pressureAt("PS01", 11.5) > 30.0);  // réservoir pressurisé
    CHECK(scenario.pressureAt("PS01", 27.5) < 10.0);  // réservoir dépressurisé
    CHECK(scenario.pressureAt("INCONNU", 20.0) == 0.0);
    for (double t = 0.0; t < 60.0; t += 0.5) {
        CHECK(scenario.pressureAt("PS03", t) >= 0.0);
    }
}

void testSimulatedBench()
{
    namespace bench = velaryon::data_simulation;
    bench::BenchConfiguration configuration{bench::defaultBenchConfiguration()};
    CHECK(configuration.telemetryChannels.size() == 5);
    CHECK(configuration.stateChannels.size() == 5);
    CHECK(configuration.stateValues.size() == 13);  // 4 vannes x 2 + 5 états d'essai
    CHECK(configuration.emissionPeriod == std::chrono::milliseconds(500));

    const std::uint64_t open{bench::stateValueIdOf(configuration.stateValues, bench::bench_channel::SV01,
                                                     TestBenchScenario::VALVE_OPEN)};
    CHECK(open != 0);
    CHECK(bench::stateValueIdOf(configuration.stateValues, bench::bench_channel::SV01, 99) == 0);
    CHECK(bench::stateValueIdOf(configuration.stateValues, 42, TestBenchScenario::VALVE_OPEN) == 0);

    // Banc démarré : les deux émetteurs tournent et se lisent par leurs interfaces.
    configuration.emissionPeriod = std::chrono::milliseconds(20);
    bench::SimulatedBench started{bench::startSimulatedBench(configuration)};
    CHECK(started.telemetryPresenter != nullptr);
    CHECK(started.statePresenter != nullptr);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    CHECK(started.telemetryPresenter->getAllTelemetryChannelIds().unwrap().size() == 5);
    CHECK(started.statePresenter->getAllStateChannelIds().unwrap().size() == 5);
    CHECK(started.telemetryPresenter->getLatestTelemetry(bench::bench_channel::PS01).is_ok());
    CHECK(started.statePresenter->getStateValue(open).is_ok());
    // Destruction des shared_ptr : arrêt et jointure des threads.
    started = {};
}

} // namespace

int main()
{
    testTelemetryPresenter();
    testStatePresenter();
    testEmitterThread();
    testScenario();
    testSimulatedBench();
    if (failures == 0) {
        std::printf("data_simulation_tests : OK\n");
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
