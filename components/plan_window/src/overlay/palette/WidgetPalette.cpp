#include "velaryon/plan_window/overlay/palette/WidgetPalette.hpp"

#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QMouseEvent>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QWheelEvent>

#include "overlay/palette/PaletteItem.hpp"
#include "overlay/palette/WidgetPreview.hpp"

namespace velaryon::plan_window::overlay::palette {

namespace {

/// Style du panneau (repris de la maquette : palette_style.py).
const QString kPaletteStyle = QStringLiteral(R"(
QFrame#palette { background: #f7f6ee; border: none; border-left: 1px solid #1a73e8; }
QScrollArea { border: none; background: #f7f6ee; }
QWidget#paletteContent { background: #f7f6ee; }
QFrame#paletteItem { background: #f7f6ee; border: 1px solid #1a73e8; }
QFrame#paletteItem:hover { background: #dce9fb; }
QFrame#palettePreview { background: transparent; border: none; }
QFrame#palettePreview:hover { background: #dce9fb; }
QLabel { color: #1a73e8; background: transparent; border: none; }
QScrollBar:vertical { background: #f7f6ee; width: 10px; border-left: 1px solid #1a73e8; }
QScrollBar::handle:vertical { background: #1a73e8; min-height: 30px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
)");

constexpr int kContentMargin = 10;
constexpr int kItemSpacing = 14;

} // namespace

WidgetPalette::WidgetPalette(
    const velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry& factoryRegistry,
    QWidget* parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("palette"));
    setStyleSheet(kPaletteStyle);
    setFixedWidth(PANEL_WIDTH);
    setAcceptDrops(true);  // pour refuser les dépôts sur le panneau lui-même
    setContextMenuPolicy(Qt::PreventContextMenu);

    // Objets possédés par leur parent Qt.
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto* content = new QWidget(scroll);
    content->setObjectName(QStringLiteral("paletteContent"));
    auto* layout = new QVBoxLayout(content);
    layout->setContentsMargins(kContentMargin, kContentMargin, kContentMargin, kContentMargin);
    layout->setSpacing(kItemSpacing);

    for (const std::shared_ptr<plan_widget_interface::IPlanWidgetFactory>& factory : factoryRegistry.factories()) {
        if (!factory) {
            continue;
        }
        QPixmap preview;
        core::Result<QPixmap, QString> made{WidgetPreview::make(*factory, PREVIEW_WIDTH)};
        if (made.is_ok()) {
            preview = made.unwrap();
        }
        layout->addWidget(new PaletteItem(factory->typeId(), factory->displayName(), preview, content),
                          0, Qt::AlignHCenter);
    }
    layout->addStretch();
    scroll->setWidget(content);

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->addWidget(scroll);
}

// Le panneau est posé sur le plan : rien ne doit « traverser » vers le plan.
void WidgetPalette::dragEnterEvent(QDragEnterEvent* event)
{
    event->ignore();
}

void WidgetPalette::dragMoveEvent(QDragMoveEvent* event)
{
    event->ignore();
}

void WidgetPalette::dropEvent(QDropEvent* event)
{
    event->ignore();
}

void WidgetPalette::wheelEvent(QWheelEvent* event)
{
    event->accept();
}

void WidgetPalette::mousePressEvent(QMouseEvent* event)
{
    event->accept();
}

} // namespace velaryon::plan_window::overlay::palette
