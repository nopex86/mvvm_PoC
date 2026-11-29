#include "velaryon/valve_control_widget/ValveControlWidget.hpp"

#include <QHBoxLayout>
#include <QVBoxLayout>

namespace velaryon::valve_control_widget {

namespace {

const QString kBlue = QStringLiteral("#1a73e8");
const QString kGrey = QStringLiteral("#9aa0a6");
const QString kBackground = QStringLiteral("#f7f6ee");

/**
 * Style repris de la maquette (valve_style.py), sans le double cadre : une
 * seule bordure épaisse (fond de `border`) de la couleur de la position.
 * %1 : couleur de la bordure et de la position ; %2 : couleur du reste.
 */
QString valveStyle(const QString& accentColor, const QString& textColor)
{
    return QStringLiteral(R"(
QWidget#valveRoot { background: transparent; }
QFrame#border { background: %1; border: none; }
QFrame#inner { background: %3; border: none; }
QLabel { color: %2; background: transparent; border: none; font-size: 16px; }
QLabel#title { font-size: 20px; padding: 6px; }
QLabel#state { color: %1; }
QFrame#separator { border: none; border-top: 2px solid %2; background: transparent; }
QPushButton {
    background: %3; color: %2; border: 2px solid %2;
    padding: 6px 12px; font-size: 16px;
}
QPushButton:hover { background: #dce9fb; }
QPushButton:pressed { background: %2; color: %3; }
QPushButton:disabled { color: %4; border-color: %4; background: %3; }
)")
        .arg(accentColor, textColor, kBackground, kGrey);
}

constexpr int kRootMargin = 12;
constexpr int kBorderWidth = 6;
constexpr int kInnerBottomMargin = 12;
constexpr int kInnerSpacing = 8;
constexpr int kValuesMargin = 16;
constexpr int kButtonMinWidth = 140;

} // namespace

ValveControlWidget::ValveControlWidget(QWidget* parent)
    : QWidget(parent)
{
    buildLayout();
    ValveControlWidgetPresentation preview;
    preview.title = QStringLiteral("SV22");
    preview.stateText = QStringLiteral("Open");
    preview.stateColor = kBlue;
    preview.pressureDeltaText = QStringLiteral("ΔP : 0 bar");
    preview.commandText = QStringLiteral("Close");
    preview.commandEnabled = true;
    applyPresentation(preview);
}

ValveControlWidget::ValveControlWidget(ValveControlWidgetViewModel& viewModel, QWidget* parent)
    : QWidget(parent)
    , m_viewModel(&viewModel)
{
    buildLayout();
    connect(&viewModel, &ValveControlWidgetViewModel::presentationChanged, this,
            &ValveControlWidget::onPresentationChanged);
    connect(m_commandButton, &QPushButton::clicked, &viewModel, &ValveControlWidgetViewModel::requestCommand);
    applyPresentation(viewModel.presentation());
}

ValveControlWidgetViewModel* ValveControlWidget::viewModel() const
{
    return m_viewModel.data();
}

void ValveControlWidget::buildLayout()
{
    setObjectName(QStringLiteral("valveRoot"));
    setAttribute(Qt::WA_StyledBackground, true);

    // Tous les widgets ci-dessous sont possédés par leur parent Qt.
    m_outerFrame = new QFrame(this);
    m_outerFrame->setObjectName(QStringLiteral("border"));
    auto* borderLayout = new QVBoxLayout(m_outerFrame);
    borderLayout->setContentsMargins(kBorderWidth, kBorderWidth, kBorderWidth, kBorderWidth);

    auto* inner = new QFrame(m_outerFrame);
    inner->setObjectName(QStringLiteral("inner"));
    auto* innerLayout = new QVBoxLayout(inner);
    innerLayout->setContentsMargins(0, 0, 0, kInnerBottomMargin);
    innerLayout->setSpacing(kInnerSpacing);
    borderLayout->addWidget(inner);

    m_titleLabel = new QLabel(inner);
    m_titleLabel->setObjectName(QStringLiteral("title"));
    m_titleLabel->setAlignment(Qt::AlignCenter);
    innerLayout->addWidget(m_titleLabel);

    auto* separator = new QFrame(inner);
    separator->setObjectName(QStringLiteral("separator"));
    separator->setFixedHeight(2);
    innerLayout->addWidget(separator);

    auto* valuesRow = new QHBoxLayout();
    valuesRow->setContentsMargins(kValuesMargin, 0, kValuesMargin, 0);
    valuesRow->setSpacing(kValuesMargin);
    m_stateLabel = new QLabel(inner);
    m_stateLabel->setObjectName(QStringLiteral("state"));
    m_stateLabel->setAlignment(Qt::AlignCenter);
    m_pressureDeltaLabel = new QLabel(inner);
    m_pressureDeltaLabel->setAlignment(Qt::AlignCenter);
    valuesRow->addWidget(m_stateLabel);
    valuesRow->addWidget(m_pressureDeltaLabel);
    innerLayout->addLayout(valuesRow);

    auto* buttonRow = new QHBoxLayout();
    m_commandButton = new QPushButton(inner);
    m_commandButton->setMinimumWidth(kButtonMinWidth);
    buttonRow->addStretch();
    buttonRow->addWidget(m_commandButton);
    buttonRow->addStretch();
    innerLayout->addLayout(buttonRow);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(kRootMargin, kRootMargin, kRootMargin, kRootMargin);
    root->addWidget(m_outerFrame);
}

void ValveControlWidget::onPresentationChanged()
{
    if (!m_viewModel.isNull()) {
        applyPresentation(m_viewModel->presentation());
    }
}

void ValveControlWidget::applyPresentation(const ValveControlWidgetPresentation& presentation)
{
    // Commandes bloquées : tout le widget est grisé.
    const QString accent = presentation.locked ? kGrey : presentation.stateColor;
    const QString text = presentation.locked ? kGrey : kBlue;
    setStyleSheet(valveStyle(accent, text));

    m_titleLabel->setText(presentation.title);
    m_stateLabel->setText(presentation.stateText);
    m_pressureDeltaLabel->setText(presentation.pressureDeltaText);
    m_commandButton->setText(presentation.commandText);
    m_commandButton->setEnabled(presentation.commandEnabled);
    // Curseur explicite : on voit au survol si la commande est possible.
    m_commandButton->setCursor(presentation.commandEnabled ? Qt::PointingHandCursor : Qt::ForbiddenCursor);
}

} // namespace velaryon::valve_control_widget
