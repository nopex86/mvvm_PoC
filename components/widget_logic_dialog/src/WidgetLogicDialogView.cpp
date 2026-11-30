#include "velaryon/widget_logic_dialog/WidgetLogicDialogView.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace velaryon::widget_logic_dialog {

using page_interface::BasePageView;
using page_interface::BasePageViewModel;

namespace {

/// Feuille de style minimaliste reprise de la maquette (maquette/widget_logic).
const QString kWidgetLogicStyle = QStringLiteral(R"(
QDialog, QWidget#page { background: #f7f6ee; }
QLabel { color: #1a73e8; background: transparent; }
QLabel#pageTitle { font-size: 18px; padding: 6px; border-bottom: 1px solid #1a73e8; }
QListWidget { background: #f7f6ee; border: none; border-right: 1px solid #1a73e8; outline: 0; }
QListWidget::item { color: #1a73e8; padding: 18px 10px; border-bottom: 1px solid #1a73e8; }
QListWidget::item:selected { background: #dce9fb; color: #1a73e8; }
QComboBox, QLineEdit, QSpinBox, QPushButton, QToolButton {
    background: #f7f6ee; color: #1a73e8; border: 1px solid #1a73e8;
    padding: 2px 6px; min-height: 20px;
}
QComboBox::drop-down { border-left: 1px solid #1a73e8; width: 18px; }
QComboBox QAbstractItemView { background: #f7f6ee; color: #1a73e8; selection-background-color: #dce9fb; selection-color: #1a73e8; }
QPushButton:hover, QToolButton:hover { background: #dce9fb; }
QFrame#row { border: none; border-bottom: 1px solid #1a73e8; }
QScrollArea { border: none; background: transparent; }
QScrollBar:vertical { background: #f7f6ee; width: 10px; border-left: 1px solid #1a73e8; }
QScrollBar::handle:vertical { background: #1a73e8; min-height: 30px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
)");

constexpr int kDialogWidth = 640;
constexpr int kDialogHeight = 420;
constexpr int kPageListWidth = 130;
constexpr int kButtonMinWidth = 80;
constexpr int kButtonMargin = 8;

} // namespace

WidgetLogicDialogView::WidgetLogicDialogView(WidgetLogicDialogViewModel& widgetLogicDialogViewModel,
                                             const PageViewFactoryList& pageViewFactoryList,
                                             QWidget* parent)
    : QDialog(parent)
    , m_widgetLogicDialogViewModel(&widgetLogicDialogViewModel)
{
    setWindowTitle(tr("Paramétrage de la logique du widget"));
    resize(kDialogWidth, kDialogHeight);
    setStyleSheet(kWidgetLogicStyle);

    // Tous les objets créés ci-dessous sont possédés par leur parent Qt.
    m_pageList = new QListWidget(this);
    m_pageList->setFixedWidth(kPageListWidth);
    m_pageList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_pageStack = new QStackedWidget(this);
    connect(m_pageList, &QListWidget::currentRowChanged,
            m_pageStack, &QStackedWidget::setCurrentIndex);

    auto* body = new QHBoxLayout();
    body->setContentsMargins(0, 0, 0, 0);
    body->setSpacing(0);
    body->addWidget(m_pageList);
    body->addWidget(m_pageStack, 1);

    auto* buttons = new QHBoxLayout();
    buttons->setContentsMargins(kButtonMargin, kButtonMargin, kButtonMargin, kButtonMargin);
    buttons->addStretch();
    auto* cancelButton = new QPushButton(tr("Annuler"), this);
    auto* applyButton = new QPushButton(tr("Appliquer"), this);
    auto* okButton = new QPushButton(tr("OK"), this);
    for (QPushButton* button : {cancelButton, applyButton, okButton}) {
        button->setMinimumWidth(kButtonMinWidth);
        button->setAutoDefault(false);
        buttons->addWidget(button);
    }
    okButton->setDefault(true);

    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(applyButton, &QPushButton::clicked, this, [this] { applyChanges(); });
    connect(okButton, &QPushButton::clicked, this, [this] {
        if (applyChanges()) {
            accept();
        }
    });

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    root->addLayout(body, 1);
    root->addLayout(buttons);

    buildPages(pageViewFactoryList);
    if (m_pageList->count() > 0) {
        m_pageList->setCurrentRow(0);
    }
    // Taille de la maquette au minimum, élargie si le contenu des pages
    // (noms de canaux...) ne tient pas.
    resize(sizeHint().expandedTo(QSize(kDialogWidth, kDialogHeight)));
}

WidgetLogicDialogViewModel* WidgetLogicDialogView::viewModel() const
{
    return m_widgetLogicDialogViewModel.data();
}

void WidgetLogicDialogView::buildPages(const PageViewFactoryList& pageViewFactoryList)
{
    if (m_widgetLogicDialogViewModel.isNull()) {
        addErrorPage(tr("Erreur"), tr("Le View-Model de la fenêtre n'existe plus."));
        return;
    }

    core::Result<QList<BasePageViewModel*>, QString> pages{m_widgetLogicDialogViewModel->pageViewModels()};
    if (pages.is_err()) {
        addErrorPage(tr("Erreur"), pages.unwrap_err());
        return;
    }

    for (BasePageViewModel* pageViewModel : pages.unwrap()) {
        const QString title = pageViewModel->title();

        std::shared_ptr<IPageViewFactory> factory;
        for (const std::shared_ptr<page_interface::IPageViewFactory>& candidate : pageViewFactoryList) {
            if (candidate && candidate->isRelevantFor(*pageViewModel)) {
                factory = candidate;
                break;
            }
        }
        if (!factory) {
            addErrorPage(title, tr("Aucune vue disponible pour cette page."));
            continue;
        }

        core::Result<QPointer<BasePageView>, QString> view{factory->createView(*pageViewModel, m_pageStack)};
        if (view.is_err()) {
            addErrorPage(title, view.unwrap_err());
            continue;
        }
        const QPointer<BasePageView>& pageView = view.unwrap();
        if (pageView.isNull()) {
            addErrorPage(title, tr("La fabrique de vue a renvoyé une vue nulle."));
            continue;
        }
        addPage(title, *pageView);
    }
}

void WidgetLogicDialogView::addPage(const QString& title, QWidget& page)
{
    m_pageList->addItem(title);
    m_pageStack->addWidget(&page);
}

void WidgetLogicDialogView::addErrorPage(const QString& title, const QString& message)
{
    auto* label = new QLabel(message, m_pageStack);
    label->setObjectName(QStringLiteral("page"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    addPage(title, *label);
}

bool WidgetLogicDialogView::applyChanges()
{
    if (m_widgetLogicDialogViewModel.isNull()) {
        QMessageBox::warning(this, windowTitle(), tr("Le View-Model de la fenêtre n'existe plus."));
        return false;
    }
    core::Result<bool, QString> applied{m_widgetLogicDialogViewModel->applyAll()};
    if (applied.is_err()) {
        QMessageBox::warning(this, windowTitle(), applied.unwrap_err());
        return false;
    }
    return true;
}

} // namespace velaryon::widget_logic_dialog
