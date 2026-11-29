#include "velaryon/plan_window/overlay/EditOverlay.hpp"

namespace velaryon::plan_window::overlay {

namespace {

/// Style des boutons (repris de la maquette : overlay_style.py).
const QString kOverlayStyle = QStringLiteral(R"(
QPushButton#overlay {
    background: #f7f6ee; color: #1a73e8; border: 1px solid #1a73e8;
    padding: 2px 6px; font-size: 12px;
}
QPushButton#overlay:hover { background: #dce9fb; }
)");

constexpr QSize kEditButtonSize{80, 26};
constexpr QSize kPanelButtonSize{28, 26};

} // namespace

EditOverlay::EditOverlay(plan::PlanView& view, plan::PlanViewModel& planViewModel,
                         const velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry& factoryRegistry)
    : QObject(&view)
    , m_view(&view)
    , m_planViewModel(&planViewModel)
{
    // Boutons et palette : widgets enfants du plan (parent Qt), posés sur son viewport.
    m_editButton = new QPushButton(tr("Edit"), &view);
    m_editButton->setFixedSize(kEditButtonSize);
    m_panelButton = new QPushButton(QStringLiteral("<"), &view);
    m_panelButton->setFixedSize(kPanelButtonSize);
    m_panelButton->hide();  // visible seulement en mode édition
    for (QPushButton* button : {m_editButton.data(), m_panelButton.data()}) {
        button->setObjectName(QStringLiteral("overlay"));
        button->setContextMenuPolicy(Qt::PreventContextMenu);
        button->setStyleSheet(kOverlayStyle);
    }

    m_palette = new palette::WidgetPalette(factoryRegistry, &view);
    m_palette->hide();

    connect(m_editButton, &QPushButton::clicked, this, [this] {
        if (!m_planViewModel.isNull()) {
            m_planViewModel->setEditMode(!m_planViewModel->isEditMode());
        }
    });
    connect(m_panelButton, &QPushButton::clicked, this, &EditOverlay::togglePalette);
    connect(&planViewModel, &plan::PlanViewModel::editModeChanged, this, &EditOverlay::onEditModeChanged);
    connect(&view, &plan::PlanView::layoutChanged, this, &EditOverlay::relayout);

    onEditModeChanged(planViewModel.isEditMode());
}

void EditOverlay::onEditModeChanged(bool enabled)
{
    m_editButton->setText(enabled ? tr("Stop Edit") : tr("Edit"));
    m_panelButton->setVisible(enabled);
    // La palette n'est visible qu'en mode édition, mais son état ouvert/fermé
    // est conservé : elle réapparaît telle quelle au retour en édition.
    m_palette->setVisible(isPaletteShown());
    relayout();
}

bool EditOverlay::isPaletteShown() const
{
    return m_paletteOpen && !m_planViewModel.isNull() && m_planViewModel->isEditMode();
}

void EditOverlay::togglePalette()
{
    setPaletteOpen(!m_paletteOpen);
}

void EditOverlay::setPaletteOpen(bool opened)
{
    m_paletteOpen = opened;
    m_palette->setVisible(isPaletteShown());
    m_panelButton->setText(opened ? QStringLiteral(">") : QStringLiteral("<"));
    relayout();
}

void EditOverlay::relayout()
{
    if (m_view.isNull()) {
        return;
    }
    const QRect vg = m_view->viewport()->geometry();
    int right = vg.x() + vg.width();
    if (isPaletteShown()) {
        const int width = m_palette->width();
        m_palette->setGeometry(right - width, vg.y(), width, vg.height());
        m_palette->raise();
        right -= width;
    }
    m_editButton->move(vg.x() + MARGIN, vg.y() + MARGIN);
    m_panelButton->move(right - m_panelButton->width() - MARGIN, vg.y() + MARGIN);
    m_editButton->raise();
    m_panelButton->raise();
}

} // namespace velaryon::plan_window::overlay
