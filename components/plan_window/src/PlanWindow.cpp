#include "velaryon/plan_window/PlanWindow.hpp"

#include <utility>

#include <QHBoxLayout>
#include <QMessageBox>

#include "velaryon/widget_logic_dialog/WidgetLogicDialogView.hpp"
#include "velaryon/widget_logic_dialog/WidgetLogicDialogViewModel.hpp"

namespace velaryon::plan_window {

using velaryon::widget_logic_dialog::WidgetLogicDialogView;
using velaryon::widget_logic_dialog::WidgetLogicDialogViewModel;

namespace {

/// Fond de la fenêtre (repris de la maquette : main.py).
const QString kWindowStyle = QStringLiteral("QWidget#planWindow { background: #f7f6ee; }");

} // namespace

PlanWindow::PlanWindow(plan::PlanViewModel& planViewModel,
                       std::shared_ptr<IPlanWidgetFactoryRegistry> factoryRegistry,
                       PageViewModelFactoryList pageViewModelFactories,
                       PageViewFactoryList pageViewFactories, QWidget* parent)
    : QWidget(parent)
    , m_pageViewModelFactories(std::move(pageViewModelFactories))
    , m_pageViewFactories(std::move(pageViewFactories))
{
    setObjectName(QStringLiteral("planWindow"));
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet(kWindowStyle);

    const IPlanWidgetFactoryRegistry& registry = *factoryRegistry;
    // Plan et overlay possédés par leur parent Qt (cette fenêtre, puis le plan).
    m_planView = new plan::PlanView(planViewModel, std::move(factoryRegistry), this);
    m_overlay = new overlay::EditOverlay(*m_planView, planViewModel, registry);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_planView);

    connect(m_planView, &plan::PlanView::configureRequested, this, &PlanWindow::openLogicDialog);
    connect(m_planView, &plan::PlanView::errorOccurred, this, &PlanWindow::showError);
}

plan::PlanView& PlanWindow::planView()
{
    return *m_planView;
}

void PlanWindow::openLogicDialog(QPointer<plan::editable_item::EditableWidgetItem> item)
{
    if (item.isNull()) {
        return;
    }
    QObject* logicWidget = item->viewModel();
    // PlanView ne transmet que des afficheurs paramétrables ; garde-fou silencieux.
    if (logicWidget == nullptr || !WidgetLogicDialogViewModel::isEditable(*logicWidget)) {
        return;
    }

    auto viewModel = std::make_unique<WidgetLogicDialogViewModel>(*logicWidget, m_pageViewModelFactories);
    // Fenêtre non modale, détruite à la fermeture ; parent Qt = cette fenêtre.
    auto* dialog = new WidgetLogicDialogView(*viewModel, m_pageViewFactories, this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    // Le dialog devient propriétaire de son View-Model (parent Qt).
    viewModel->setParent(dialog);
    static_cast<void>(viewModel.release());
    dialog->open();
}

void PlanWindow::showError(const QString& message)
{
    QMessageBox::warning(this, tr("Plan"), message);
}

} // namespace velaryon::plan_window
