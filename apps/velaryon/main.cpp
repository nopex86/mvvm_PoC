/**
 * @file main.cpp
 * @brief Racine de composition de l'application opérateur (ADR-0016, ADR-0018).
 *
 * Seul endroit qui choisit les implémentations concrètes : banc simulé,
 * contrôle de vanne SV01, pages de la fenêtre de logique, plan. Chaque
 * composant concret est assemblé par sa façade ; ce fichier ne fait que les
 * relier (canaux du banc -> canaux par défaut de la vanne).
 */

#include <chrono>
#include <cstdint>
#include <memory>

#include <QApplication>
#include <QMainWindow>
#include <QObject>
#include <QPointF>
#include <QTimer>
#include <QtDebug>

#include "velaryon/data_simulation/SimulatedBench.hpp"
#include "velaryon/data_simulation/TestBenchScenario.hpp"
#include "velaryon/logic_pages/LogicPages.hpp"
#include "velaryon/plan_window/PlanWindow.hpp"
#include "velaryon/plan_window/plan/PlanViewModel.hpp"
#include "velaryon/plan_window/widget_catalog/PlanWidgetFactoryRegistry.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgets.hpp"

namespace {

using velaryon::data_simulation::BenchConfiguration;
using velaryon::data_simulation::TestBenchScenario;
using velaryon::data_simulation::stateValueIdOf;
using velaryon::valve_control_widget::ValveControlWidgetChannelDefaults;
using velaryon::valve_control_widget::ValveControlWidgetPreset;
namespace bench_channel = velaryon::data_simulation::bench_channel;

/// Rafraîchissement des afficheurs : 30 Hz.
constexpr std::chrono::milliseconds kRefreshPeriod{1000 / 30};

/// Canaux par défaut d'une vanne du banc : position, pressions amont / aval, état de l'essai.
ValveControlWidgetChannelDefaults valveDefaults(const BenchConfiguration& bench, std::uint64_t positionChannelId,
                                                std::uint64_t upstreamChannelId, std::uint64_t downstreamChannelId)
{
    ValveControlWidgetChannelDefaults defaults;
    defaults.positionChannelId = positionChannelId;
    defaults.openValueId = stateValueIdOf(bench.stateValues, positionChannelId, TestBenchScenario::VALVE_OPEN);
    defaults.closedValueId = stateValueIdOf(bench.stateValues, positionChannelId, TestBenchScenario::VALVE_CLOSED);
    defaults.upstreamPressureChannelId = upstreamChannelId;
    defaults.downstreamPressureChannelId = downstreamChannelId;
    defaults.testChannelId = bench_channel::TEST;
    defaults.armedValueId = stateValueIdOf(bench.stateValues, bench_channel::TEST, TestBenchScenario::TEST_ARMED);
    defaults.fireValueId = stateValueIdOf(bench.stateValues, bench_channel::TEST, TestBenchScenario::TEST_FIRE);
    return defaults;
}

} // namespace

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // Données : banc simulé, un thread émetteur par presenter (2 Hz).
    const BenchConfiguration benchConfiguration = velaryon::data_simulation::defaultBenchConfiguration();
    const velaryon::data_simulation::SimulatedBench bench{
        velaryon::data_simulation::startSimulatedBench(benchConfiguration)};

    // Timer de rafraîchissement partagé par tous les afficheurs (30 Hz) ;
    // déclaré avant la fenêtre : il survit aux View-Models qui s'y connectent.
    QTimer refreshTimer;
    refreshTimer.start(kRefreshPeriod);

    // Afficheurs disponibles dans la palette.
    const QString valveTypeId = QStringLiteral("valve_control_widget.SV01");
    auto registry = std::make_shared<velaryon::plan_window::widget_catalog::PlanWidgetFactoryRegistry>();
    velaryon::core::Result<bool, QString> valves{velaryon::valve_control_widget::registerValveControlWidgets(
        *registry, bench.telemetryPresenter, bench.statePresenter, refreshTimer,
        {ValveControlWidgetPreset{valveTypeId, QObject::tr("Contrôle vanne SV01"),
                                  valveDefaults(benchConfiguration, bench_channel::SV01, bench_channel::PS01,
                                                bench_channel::PS03)}})};
    if (valves.is_err()) {
        qWarning().noquote() << valves.unwrap_err();
    }

    // Pages de la fenêtre de logique : chacune n'apparaît que si l'afficheur en a la capacité.
    velaryon::logic_pages::PageFactories pages{
        velaryon::logic_pages::createPageFactories(bench.statePresenter, bench.telemetryPresenter)};

    // Le View-Model du plan est déclaré avant la fenêtre : il lui survit.
    // Pas encore de support de sauvegarde (load()/save() renvoient Err).
    velaryon::plan_window::plan::PlanViewModel planViewModel(registry, nullptr);
    velaryon::core::Result<std::uint64_t, QString> placed{planViewModel.addWidget(valveTypeId, QPointF(0, 0))};
    if (placed.is_err()) {
        qWarning().noquote() << placed.unwrap_err();
    }

    QMainWindow window;
    window.setWindowTitle(QObject::tr("Plan"));
    window.setCentralWidget(new velaryon::plan_window::PlanWindow(planViewModel, registry,
                                                                   std::move(pages.viewModelFactories),
                                                                   std::move(pages.viewFactories), &window));
    window.resize(960, 600);
    window.show();
    return app.exec();
}
