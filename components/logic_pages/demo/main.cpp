/**
 * @file main.cpp
 * @brief Démo de logic_pages : la fenêtre de logique avec les quatre vraies pages.
 *
 * L'afficheur factice implémente les quatre capacités de paramétrage (lecture
 * d'état, lecture de télémétrie, émission de commandes, affichage d'état) ; ses
 * réglages appliqués s'écrivent dans le journal. Les canaux proposés viennent
 * du banc simulé.
 */

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <QApplication>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include "velaryon/core/result.hpp"
#include "velaryon/data_reader_interface/state_data_reader/ICommandEmitter.hpp"
#include "velaryon/data_reader_interface/state_data_reader/IStateChannelReader.hpp"
#include "velaryon/data_reader_interface/state_data_reader/IStateDisplay.hpp"
#include "velaryon/data_reader_interface/telemetry_data_reader/ITelemetryChannelReader.hpp"
#include "velaryon/data_simulation/SimulatedBench.hpp"
#include "velaryon/data_simulation/TestBenchScenario.hpp"
#include "velaryon/logic_pages/LogicPages.hpp"
#include "velaryon/logic_widget_interface/ILogicWidget.hpp"
#include "velaryon/widget_logic_dialog/WidgetLogicDialogView.hpp"
#include "velaryon/widget_logic_dialog/WidgetLogicDialogViewModel.hpp"

namespace {

namespace reader = velaryon::data_reader_interface;
namespace bench_channel = velaryon::data_simulation::bench_channel;
using velaryon::core::Result;
using velaryon::data_simulation::TestBenchScenario;
using velaryon::data_simulation::stateValueIdOf;

using Journal = std::function<void(const QString&)>;

/// Remplace l'élément de même clé, ou l'ajoute.
template <typename T, typename Key>
Result<bool, std::string> upsert(std::vector<T>& items, const T& item, Key key)
{
    auto found = std::find_if(items.begin(), items.end(), [&](const T& existing) { return key(existing) == key(item); });
    if (found == items.end()) {
        items.push_back(item);
    } else {
        *found = item;
    }
    return Result<bool, std::string>(velaryon::core::ok_tag, true);
}

/// Afficheur factice doté des quatre capacités de paramétrage.
class DemoParameterizableWidget final : public QObject,
                                        public velaryon::logic_widget_interface::ILogicWidget,
                                        public reader::state_data_reader::IStateChannelReader,
                                        public reader::telemetry_data_reader::ITelemetryChannelReader,
                                        public reader::state_data_reader::ICommandEmitter,
                                        public reader::state_data_reader::IStateDisplay {
public:
    using StateChannelParameters = reader::state_data_reader::StateChannelParameters;
    using StateValueParameters = reader::state_data_reader::StateValueParameters;
    using TelemetryChannelParameters = reader::telemetry_data_reader::TelemetryChannelParameters;
    using CommandChannelParameters = reader::state_data_reader::CommandChannelParameters;
    using DisplayStateChannelParameters = reader::state_data_reader::DisplayStateChannelParameters;
    using DisplayStateValueParameters = reader::state_data_reader::DisplayStateValueParameters;

    DemoParameterizableWidget(const velaryon::data_simulation::BenchConfiguration& bench, Journal journal)
        : m_journal(std::move(journal))
    {
        const std::vector<velaryon::data_interface::state_data::StateValue>& values{bench.stateValues};
        const std::uint64_t open{stateValueIdOf(values, bench_channel::SV01, TestBenchScenario::VALVE_OPEN)};
        const std::uint64_t closed{stateValueIdOf(values, bench_channel::SV01, TestBenchScenario::VALVE_CLOSED)};
        m_stateChannels = {{1, "Position", bench_channel::SV01}};
        m_stateValues = {{open, "#2e7d32"}, {closed, "#5f6368"}};
        m_telemetryChannels = {{1, "Pression amont", bench_channel::PS01, 1},
                               {2, "Pression aval", bench_channel::PS03, 1}};
        m_commandChannels = {{1, "Ouvrir", bench_channel::SV01, open}, {2, "Fermer", bench_channel::SV01, closed}};
        m_displayChannels = {{1, "État affiché", bench_channel::SV01}};
        m_displayValues = {{1, 1, "Ouverte", open}, {2, 1, "Fermée", closed}};
    }

    // -- IStateChannelReader
    Result<std::vector<StateChannelParameters>, std::string> getStateChannelParameters() const override
    {
        return {velaryon::core::ok_tag, m_stateChannels};
    }
    Result<bool, std::string> setStateChannelParameters(const StateChannelParameters& p) override
    {
        log("canal d'état", p.label, p.sourceChannelId);
        return upsert(m_stateChannels, p, [](const auto& x) { return x.displayChannelId; });
    }
    Result<std::vector<StateValueParameters>, std::string> getStateValueParameters() const override
    {
        return {velaryon::core::ok_tag, m_stateValues};
    }
    Result<bool, std::string> setStateValueParameters(const StateValueParameters& p) override
    {
        m_journal(QStringLiteral("valeur d'état %1 : couleur %2").arg(p.stateValueId).arg(QString::fromStdString(p.color)));
        return upsert(m_stateValues, p, [](const auto& x) { return x.stateValueId; });
    }

    // -- ITelemetryChannelReader
    Result<std::vector<TelemetryChannelParameters>, std::string> getTelemetryChannelParameters() const override
    {
        return {velaryon::core::ok_tag, m_telemetryChannels};
    }
    Result<bool, std::string> setTelemetryChannelParameters(const TelemetryChannelParameters& p) override
    {
        log("canal de télémétrie", p.label, p.sourceChannelId);
        return upsert(m_telemetryChannels, p, [](const auto& x) { return x.displayChannelId; });
    }

    // -- ICommandEmitter
    Result<std::vector<CommandChannelParameters>, std::string> getCommandChannelParameters() const override
    {
        return {velaryon::core::ok_tag, m_commandChannels};
    }
    Result<bool, std::string> setCommandChannelParameters(const CommandChannelParameters& p) override
    {
        log("commande", p.label, p.sourceChannelId);
        return upsert(m_commandChannels, p, [](const auto& x) { return x.commandChannelId; });
    }

    // -- IStateDisplay
    Result<std::vector<DisplayStateChannelParameters>, std::string> getDisplayStateChannelParameters() const override
    {
        return {velaryon::core::ok_tag, m_displayChannels};
    }
    Result<bool, std::string> setDisplayStateChannelParameters(const DisplayStateChannelParameters& p) override
    {
        log("canal affiché", p.label, p.sourceChannelId);
        return upsert(m_displayChannels, p, [](const auto& x) { return x.displayChannelId; });
    }
    Result<std::vector<DisplayStateValueParameters>, std::string> getDisplayStateValueParameters() const override
    {
        return {velaryon::core::ok_tag, m_displayValues};
    }
    Result<bool, std::string> setDisplayStateValueParameters(const DisplayStateValueParameters& p) override
    {
        m_journal(QStringLiteral("état affiché « %1 » : valeur source %2")
                      .arg(QString::fromStdString(p.label))
                      .arg(p.stateValueId));
        return upsert(m_displayValues, p, [](const auto& x) { return x.displayStateValueId; });
    }

private:
    void log(const char* kind, const std::string& label, std::uint64_t source) const
    {
        m_journal(QStringLiteral("%1 « %2 » : source %3")
                      .arg(QString::fromUtf8(kind), QString::fromStdString(label))
                      .arg(source));
    }

    Journal m_journal;
    std::vector<StateChannelParameters> m_stateChannels;
    std::vector<StateValueParameters> m_stateValues;
    std::vector<TelemetryChannelParameters> m_telemetryChannels;
    std::vector<CommandChannelParameters> m_commandChannels;
    std::vector<DisplayStateChannelParameters> m_displayChannels;
    std::vector<DisplayStateValueParameters> m_displayValues;
};

} // namespace

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    const velaryon::data_simulation::BenchConfiguration benchConfiguration{
        velaryon::data_simulation::defaultBenchConfiguration()};
    const velaryon::data_simulation::SimulatedBench bench{
        velaryon::data_simulation::startSimulatedBench(benchConfiguration)};
    const velaryon::logic_pages::PageFactories pages{
        velaryon::logic_pages::createPageFactories(bench.statePresenter, bench.telemetryPresenter)};

    QWidget window;
    window.setWindowTitle(QStringLiteral("Démo logic_pages"));
    auto* layout = new QVBoxLayout(&window);
    auto* open = new QPushButton(QStringLiteral("Ouvrir la fenêtre de logique"), &window);
    auto* journal = new QPlainTextEdit(&window);
    journal->setReadOnly(true);
    layout->addWidget(open);
    layout->addWidget(journal);

    DemoParameterizableWidget widget(benchConfiguration,
                                     [journal](const QString& line) { journal->appendPlainText(line); });

    QObject::connect(open, &QPushButton::clicked, &window, [&]() {
        using velaryon::widget_logic_dialog::WidgetLogicDialogView;
        using velaryon::widget_logic_dialog::WidgetLogicDialogViewModel;
        // Même schéma que PlanWindow : dialog non modal, propriétaire de son View-Model.
        auto viewModel = std::make_unique<WidgetLogicDialogViewModel>(widget, pages.viewModelFactories);
        auto* dialog = new WidgetLogicDialogView(*viewModel, pages.viewFactories, &window);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        viewModel->setParent(dialog);
        static_cast<void>(viewModel.release());
        journal->appendPlainText(QStringLiteral("--- fenêtre ouverte"));
        dialog->open();
    });

    window.resize(480, 360);
    window.show();
    return app.exec();
}
