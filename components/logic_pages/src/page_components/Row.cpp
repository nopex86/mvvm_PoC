#include "page_components/Row.hpp"

#include "page_components/PageComponents.hpp"

namespace velaryon::logic_pages::page_components {

namespace {

constexpr int kHorizontalMargin = 8;
constexpr int kVerticalMargin = 4;

} // namespace

Row::Row(QWidget* parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("row"));
    // Layout possédé par la ligne (parent Qt).
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(kHorizontalMargin, kVerticalMargin, kHorizontalMargin, kVerticalMargin);
    m_layout->setSpacing(PageComponents::ROW_SPACING);
}

void Row::addWidget(QWidget& widget, int stretch)
{
    m_layout->addWidget(&widget, stretch);
}

void Row::addSpacing(int size)
{
    m_layout->addSpacing(size);
}

void Row::addStretch()
{
    m_layout->addStretch();
}

void Row::insertWidget(int index, QWidget& widget, int stretch)
{
    m_layout->insertWidget(index, &widget, stretch);
}

int Row::count() const
{
    return m_layout->count();
}

} // namespace velaryon::logic_pages::page_components
