#include "velaryon/plan_window/plan/editable_item/ResizeInteraction.hpp"

#include <algorithm>

namespace velaryon::plan_window::plan::editable_item {

namespace {

bool movesLeft(ResizeHandle h)
{
    return h == ResizeHandle::TopLeft || h == ResizeHandle::Left || h == ResizeHandle::BottomLeft;
}
bool movesRight(ResizeHandle h)
{
    return h == ResizeHandle::TopRight || h == ResizeHandle::Right || h == ResizeHandle::BottomRight;
}
bool movesTop(ResizeHandle h)
{
    return h == ResizeHandle::TopLeft || h == ResizeHandle::Top || h == ResizeHandle::TopRight;
}
bool movesBottom(ResizeHandle h)
{
    return h == ResizeHandle::BottomLeft || h == ResizeHandle::Bottom || h == ResizeHandle::BottomRight;
}

} // namespace

std::array<QRectF, RESIZE_HANDLE_COUNT> ResizeInteraction::handleRects(const QRectF& rect,
                                                                       double handleSize) const
{
    const double s = std::min(handleSize, std::min(rect.width(), rect.height()) / 3.0);
    const double left = rect.left();
    const double top = rect.top();
    const double right = rect.right() - s;
    const double bottom = rect.bottom() - s;
    const double midX = rect.center().x() - s / 2.0;
    const double midY = rect.center().y() - s / 2.0;
    return {
        QRectF(left, top, s, s),   QRectF(midX, top, s, s),    QRectF(right, top, s, s),
        QRectF(left, midY, s, s),  QRectF(right, midY, s, s),
        QRectF(left, bottom, s, s), QRectF(midX, bottom, s, s), QRectF(right, bottom, s, s),
    };
}

std::optional<ResizeHandle> ResizeInteraction::handleAt(const QRectF& rect, double handleSize,
                                                        const QPointF& pos) const
{
    const std::array<QRectF, RESIZE_HANDLE_COUNT> rects{handleRects(rect, handleSize)};
    for (std::size_t i = 0; i < rects.size(); ++i) {
        if (rects[i].contains(pos)) {
            return static_cast<ResizeHandle>(i);
        }
    }
    return std::nullopt;
}

void ResizeInteraction::begin(ResizeHandle handle, const QPointF& scenePos, const QRectF& sceneRect)
{
    m_activeHandle = handle;
    m_pressScenePos = scenePos;
    m_pressRect = sceneRect;
}

QRectF ResizeInteraction::update(const QPointF& scenePos, const QSizeF& minimumSize) const
{
    QRectF r = m_pressRect;
    if (!m_activeHandle) {
        return r;
    }
    const ResizeHandle h = *m_activeHandle;
    const QPointF d = scenePos - m_pressScenePos;
    if (movesLeft(h)) {
        r.setLeft(std::min(r.left() + d.x(), r.right() - minimumSize.width()));
    }
    if (movesRight(h)) {
        r.setRight(std::max(r.right() + d.x(), r.left() + minimumSize.width()));
    }
    if (movesTop(h)) {
        r.setTop(std::min(r.top() + d.y(), r.bottom() - minimumSize.height()));
    }
    if (movesBottom(h)) {
        r.setBottom(std::max(r.bottom() + d.y(), r.top() + minimumSize.height()));
    }
    return r;
}

void ResizeInteraction::end()
{
    m_activeHandle.reset();
}

bool ResizeInteraction::isActive() const
{
    return m_activeHandle.has_value();
}

Qt::CursorShape ResizeInteraction::cursorFor(std::optional<ResizeHandle> handle)
{
    if (!handle) {
        return Qt::SizeAllCursor;
    }
    switch (*handle) {
    case ResizeHandle::TopLeft:
    case ResizeHandle::BottomRight:
        return Qt::SizeFDiagCursor;
    case ResizeHandle::TopRight:
    case ResizeHandle::BottomLeft:
        return Qt::SizeBDiagCursor;
    case ResizeHandle::Left:
    case ResizeHandle::Right:
        return Qt::SizeHorCursor;
    case ResizeHandle::Top:
    case ResizeHandle::Bottom:
        return Qt::SizeVerCursor;
    }
    return Qt::SizeAllCursor;
}

} // namespace velaryon::plan_window::plan::editable_item
