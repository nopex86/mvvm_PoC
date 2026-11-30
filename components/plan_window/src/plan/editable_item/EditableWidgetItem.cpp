#include "velaryon/plan_window/plan/editable_item/EditableWidgetItem.hpp"

#include <algorithm>

#include <QColor>
#include <QGraphicsScene>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>
#include <QPainter>
#include <QPen>

namespace velaryon::plan_window::plan::editable_item {

namespace {

const QColor kBlue{0x1a, 0x73, 0xe8};
constexpr double kSelectionPenWidth = 3.0;
constexpr double kBoundingMargin = 3.0;

} // namespace

EditableWidgetItem::EditableWidgetItem(std::unique_ptr<QWidget> content, const QRectF& geometry,
                                       QGraphicsItem* parent)
    : QGraphicsObject(parent)
    , m_rect(0.0, 0.0, geometry.width(), geometry.height())
    , m_minimumSize(MIN_SIZE)
{
    setPos(geometry.topLeft());

    if (content) {
        const QSize hint = content->minimumSizeHint();
        if (hint.isValid()) {
            m_minimumSize = m_minimumSize.expandedTo(QSizeF(hint));
        }
        // Pas de fond autour du contenu : seul ce que dessine le widget est visible.
        content->setAttribute(Qt::WA_TranslucentBackground);
        // Le proxy est un item enfant (propriété QGraphicsItem) ; il devient
        // propriétaire du widget embarqué.
        m_proxy = new QGraphicsProxyWidget(this);
        m_proxy->setWidget(content.release());
        // Derrière l'item : cadre de sélection et poignées dessinés par-dessus.
        m_proxy->setFlag(QGraphicsItem::ItemStacksBehindParent);
        m_proxy->setGeometry(m_rect);
    }
    setEditMode(false);
}

QRectF EditableWidgetItem::sceneGeometry() const
{
    return QRectF(pos(), m_rect.size());
}

void EditableWidgetItem::setSceneGeometry(const QRectF& geometry)
{
    if (geometry == sceneGeometry()) {
        return;
    }
    prepareGeometryChange();
    setPos(geometry.topLeft());
    m_rect = QRectF(0.0, 0.0, geometry.width(), geometry.height());
    if (!m_proxy.isNull()) {
        m_proxy->setGeometry(m_rect);
    }
    update();
}

void EditableWidgetItem::setEditMode(bool enabled)
{
    m_editMode = enabled;
    setFlag(QGraphicsItem::ItemIsMovable, enabled);
    setFlag(QGraphicsItem::ItemIsSelectable, enabled);
    if (!enabled) {
        setSelected(false);
    }
    setCursor(enabled ? Qt::SizeAllCursor : Qt::ArrowCursor);
    applyInteractionMode();
    update();
}

bool EditableWidgetItem::isEditMode() const
{
    return m_editMode;
}

QObject* EditableWidgetItem::viewModel() const
{
    if (m_proxy.isNull()) {
        return nullptr;
    }
    auto* provider = dynamic_cast<velaryon::view_model_provider_interface::IViewModelProvider*>(m_proxy->widget());
    return provider != nullptr ? provider->viewModel() : nullptr;
}

QRectF EditableWidgetItem::boundingRect() const
{
    return m_rect.adjusted(-kBoundingMargin, -kBoundingMargin, kBoundingMargin, kBoundingMargin);
}

void EditableWidgetItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*)
{
    if (!(m_editMode && isSelected())) {
        return;
    }
    painter->setRenderHint(QPainter::Antialiasing);
    QPen pen(kBlue);
    pen.setWidthF(kSelectionPenWidth);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(m_rect);

    painter->setPen(Qt::NoPen);
    painter->setBrush(kBlue);
    for (const QRectF& handle : m_resizeInteraction.handleRects(m_rect, handleSize())) {
        painter->drawRect(handle);
    }
}

void EditableWidgetItem::hoverMoveEvent(QGraphicsSceneHoverEvent* event)
{
    if (m_editMode) {
        std::optional<ResizeHandle> handle;
        if (isSelected()) {
            handle = m_resizeInteraction.handleAt(m_rect, handleSize(), event->pos());
        }
        setCursor(ResizeInteraction::cursorFor(handle));
    }
    QGraphicsObject::hoverMoveEvent(event);
}

void EditableWidgetItem::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    if (m_editMode && event->button() == Qt::LeftButton) {
        if (isSelected()) {
            const std::optional<ResizeHandle> handle{m_resizeInteraction.handleAt(m_rect, handleSize(), event->pos())};
            if (handle) {
                m_resizeInteraction.begin(*handle, event->scenePos(), sceneGeometry());
                event->accept();
                return;
            }
        }
        m_moveStartPos = pos();
    }
    QGraphicsObject::mousePressEvent(event);
}

void EditableWidgetItem::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
    if (m_resizeInteraction.isActive()) {
        setSceneGeometry(m_resizeInteraction.update(event->scenePos(), m_minimumSize));
        event->accept();
        return;
    }
    QGraphicsObject::mouseMoveEvent(event);
}

void EditableWidgetItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    if (m_resizeInteraction.isActive()) {
        m_resizeInteraction.end();
        emit geometryEdited(sceneGeometry());
        event->accept();
        return;
    }
    QGraphicsObject::mouseReleaseEvent(event);
    if (m_moveStartPos && *m_moveStartPos != pos()) {
        emit geometryEdited(sceneGeometry());
    }
    m_moveStartPos.reset();
}

double EditableWidgetItem::viewScale() const
{
    const QGraphicsScene* itemScene = scene();
    if (itemScene == nullptr || itemScene->views().isEmpty()) {
        return 1.0;
    }
    const double scale = itemScene->views().constFirst()->transform().m11();
    return scale > 0.0 ? scale : 1.0;
}

double EditableWidgetItem::handleSize() const
{
    return HANDLE_PX / viewScale();
}

void EditableWidgetItem::applyInteractionMode()
{
    setAcceptedMouseButtons(m_editMode ? Qt::LeftButton : Qt::NoButton);
    // Hors édition, l'item (posé par-dessus le proxy) ne doit pas capter le
    // survol : sinon le widget embarqué ne reçoit jamais :hover.
    setAcceptHoverEvents(m_editMode);
    if (!m_proxy.isNull()) {
        m_proxy->setAcceptHoverEvents(!m_editMode);
        m_proxy->setAcceptedMouseButtons(m_editMode ? Qt::NoButton : Qt::AllButtons);
    }
}

} // namespace velaryon::plan_window::plan::editable_item
