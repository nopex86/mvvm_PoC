#include "velaryon/widget_logic_dialog/page_interface/BasePageView.hpp"

#include <QLabel>
#include <QScrollArea>

#include <algorithm>
#include <memory>

namespace velaryon::widget_logic_dialog::page_interface {

BasePageView::BasePageView(BasePageViewModel& viewModel, QWidget* parent)
    : QWidget(parent)
    , m_viewModel(&viewModel)
{
    setObjectName(QStringLiteral("page"));

    // Les objets créés ci-dessous sont possédés par leur parent Qt.
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto* title = new QLabel(viewModel.title(), this);
    title->setObjectName(QStringLiteral("pageTitle"));
    title->setAlignment(Qt::AlignCenter);
    root->addWidget(title);

    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto* content = new QWidget(scroll);
    content->setObjectName(QStringLiteral("page"));
    m_contentLayout = new QVBoxLayout(content);
    m_contentLayout->setContentsMargins(0, 0, 0, 0);
    m_contentLayout->setSpacing(0);
    m_contentLayout->addStretch();

    scroll->setWidget(content);
    root->addWidget(scroll);
}

BasePageViewModel* BasePageView::viewModel() const
{
    return m_viewModel.data();
}

void BasePageView::addContentWidget(QWidget& widget)
{
    if (m_contentLayout.isNull()) {
        return;
    }
    // Insère avant l'étirement final pour garder les lignes en haut de page.
    m_contentLayout->insertWidget(m_contentLayout->count() - 1, &widget);
}

QSize BasePageView::sizeHint() const
{
    QSize hint = QWidget::sizeHint();
    if (!m_contentLayout.isNull()) {
        // Largeur du contenu + barre de défilement verticale éventuelle.
        constexpr int kScrollBarAllowance = 12;
        hint.setWidth(std::max(hint.width(), m_contentLayout->sizeHint().width() + kScrollBarAllowance));
    }
    return hint;
}

void BasePageView::clearContent()
{
    if (m_contentLayout.isNull()) {
        return;
    }
    // Garde l'étirement final (dernier élément).
    while (m_contentLayout->count() > 1) {
        std::unique_ptr<QLayoutItem> item(m_contentLayout->takeAt(0));
        if (QWidget* widget = item->widget()) {
            widget->hide();
            widget->deleteLater();
        }
    }
}

} // namespace velaryon::widget_logic_dialog::page_interface
