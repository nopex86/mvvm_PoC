/**
 * @file main.cpp
 * @brief Démo de valve_control_widget : une vanne SV01 seule, hors du plan.
 *
 * Alimentée par le banc simulé (2 Hz) et rafraîchie à 30 Hz. Le scénario d'essai
 * dure 30 s : STANDBY, ARMED, FIRE, SAFING. En ARMED et FIRE le contrôle est
 * grisé ; la bordure suit la position de la vanne.
 */

#include <chrono>
#include <cstdint>

#include <QApplication>
#include <QLabel>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QtDebug>

#include "velaryon/data_simulation/SimulatedBench.hpp"
#include "velaryon/data_simulation/TestBenchScenario.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetChannelDefaults.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetFactory.hpp"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    namespace bench_channel = velaryon::data_simulation::bench_channel;
    using velaryon::data_simulation::TestBenchScenario;
    using velaryon::data_simulation::stateValueIdOf;

    const velaryon::data_simulation::BenchConfiguration benchConfiguration{
        velaryon::data_simulation::defaultBenchConfiguration()};
    const velaryon::data_simulation::SimulatedBench bench{
        velaryon::data_simulation::startSimulatedBench(benchConfiguration)};
    const std::vector<velaryon::data_interface::state_data::StateValue>& values{benchConfiguration.stateValues};

    // Déclaré avant la fenêtre : il survit au View-Model qui s'y connecte.
    QTimer refreshTimer;
    refreshTimer.start(std::chrono::milliseconds(1000 / 30));

    velaryon::valve_control_widget::ValveControlWidgetChannelDefaults defaults;
    defaults.positionChannelId = bench_channel::SV01;
    defaults.openValueId = stateValueIdOf(values, bench_channel::SV01, TestBenchScenario::VALVE_OPEN);
    defaults.closedValueId = stateValueIdOf(values, bench_channel::SV01, TestBenchScenario::VALVE_CLOSED);
    defaults.upstreamPressureChannelId = bench_channel::PS01;
    defaults.downstreamPressureChannelId = bench_channel::PS03;
    defaults.testChannelId = bench_channel::TEST;
    defaults.armedValueId = stateValueIdOf(values, bench_channel::TEST, TestBenchScenario::TEST_ARMED);
    defaults.fireValueId = stateValueIdOf(values, bench_channel::TEST, TestBenchScenario::TEST_FIRE);

    velaryon::valve_control_widget::ValveControlWidgetFactory factory(
        QStringLiteral("valve_control_widget.SV01"), QStringLiteral("Contrôle vanne SV01"), bench.telemetryPresenter,
        bench.statePresenter, refreshTimer, defaults);

    QWidget window;
    window.setWindowTitle(QStringLiteral("Démo valve_control_widget"));
    auto* layout = new QVBoxLayout(&window);
    layout->addWidget(new QLabel(QStringLiteral("Cycle d'essai de 30 s : STANDBY, ARMED, FIRE, SAFING."), &window));

    velaryon::core::Result<std::unique_ptr<QWidget>, QString> valve{factory.createWidget()};
    if (valve.is_err()) {
        qWarning().noquote() << valve.unwrap_err();
        return 1;
    }
    QWidget* valveWidget = std::move(valve).unwrap().release();
    valveWidget->setMinimumSize(factory.defaultSize().toSize());
    layout->addWidget(valveWidget);  // la fenêtre devient le parent Qt de la vanne

    window.show();
    return app.exec();
}
