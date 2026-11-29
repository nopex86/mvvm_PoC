#include "overlay/palette/PaletteItem.hpp"

#include <QApplication>
#include <QDrag>
#include <QLabel>
#include <QMimeData>
#include <QMouseEvent>
#include <QVBoxLayout>

#include "widget_catalog/WidgetMimeData.hpp"

namespace velaryon::plan_window::overlay::palette {

namespace {

constexpr QSize kFallbackSize(120, 80);

QPoint mousePos(const QMouseEvent& event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event.position().toPoint();
#else
    return event.pos();
#endif
}

} // namespace

PaletteItem::PaletteItem(const QString& typeId, const QString& displayName, const QPixmap& preview,
                         QWidget* parent)
    : QFrame(parent)
    , m_typeId(typeId)
{
    setCursor(Qt::OpenHandCursor);

    auto* label = new QLabel(this);
    label->setAttribute(Qt::WA_TransparentForMouseEvents);
    label->setAlignment(Qt::AlignCenter);
    if (preview.isNull()) {
        setObjectName(QStringLiteral("paletteItem"));
        setFixedSize(kFallbackSize);
        label->setText(displayName);
    } else {
        setObjectName(QStringLiteral("palettePreview"));
        const double ratio = preview.devicePixelRatio();
        setFixedSize(QSize(static_cast<int>(preview.width() / ratio),
                           static_cast<int>(preview.height() / ratio)));
        label->setPixmap(preview);
    }

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(label);
}

void PaletteItem::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        m_pressPos = mousePos(*event);
    }
}

void PaletteItem::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_pressPos || !(event->buttons() & Qt::LeftButton)) {
        return;
    }
    if ((mousePos(*event) - *m_pressPos).manhattanLength() < QApplication::startDragDistance()) {
        return;
    }
    // QDrag : parent Qt = cet élément ; il prend possession des données glissées.
    auto* drag = new QDrag(this);
    drag->setMimeData(widget_catalog::WidgetMimeData::encode(m_typeId).release());
    drag->setPixmap(grab());
    drag->setHotSpot(*m_pressPos);
    m_pressPos.reset();
    drag->exec(Qt::CopyAction);
}

void PaletteItem::mouseReleaseEvent(QMouseEvent*)
{
    m_pressPos.reset();
}

} // namespace velaryon::plan_window::overlay::palette
