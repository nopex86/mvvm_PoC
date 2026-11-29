#include "page_components/CollapsibleGroup.hpp"

namespace velaryon::logic_pages::page_components {

CollapsibleGroup::CollapsibleGroup(QWidget* parent)
    : QWidget(parent)
{
    // Tous les objets ci-dessous sont possédés par leur parent Qt.
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    m_header = new Row(this);
    m_header->addStretch();
    m_toggle = new QToolButton(m_header);
    m_toggle->setFixedWidth(TOGGLE_WIDTH);
    m_header->addWidget(*m_toggle);
    outer->addWidget(m_header);

    m_body = new QWidget(this);
    m_bodyLayout = new QVBoxLayout(m_body);
    m_bodyLayout->setContentsMargins(0, 0, 0, 0);
    m_bodyLayout->setSpacing(0);
    outer->addWidget(m_body);

    connect(m_toggle, &QToolButton::clicked, this, [this] { setExpanded(!isExpanded()); });
    setExpanded(true);
}

void CollapsibleGroup::addHeaderWidget(QWidget& widget, int stretch)
{
    // Avant l'espace extensible et le bouton ∨/∧ (deux derniers éléments).
    m_header->insertWidget(m_header->count() - 2, widget, stretch);
}

void CollapsibleGroup::addRow(Row& row)
{
    m_bodyLayout->addWidget(&row);
}

void CollapsibleGroup::setExpanded(bool expanded)
{
    m_body->setVisible(expanded);
    m_toggle->setText(expanded ? QStringLiteral("∧") : QStringLiteral("∨"));
}

bool CollapsibleGroup::isExpanded() const
{
    return !m_body->isHidden();
}

} // namespace velaryon::logic_pages::page_components
