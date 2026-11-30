#include "velaryon/plan_window/plan/PlanView.hpp"

#include <algorithm>
#include <utility>

#include <QContextMenuEvent>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QKeyEvent>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QShowEvent>
#include <QTransform>
#include <QWheelEvent>

#include "velaryon/logic_widget_interface/ILogicWidget.hpp"
#include "plan/ItemContextMenu.hpp"
#include "widget_catalog/WidgetMimeData.hpp"

namespace velaryon::plan_window::plan {

namespace WidgetMimeData = widget_catalog::WidgetMimeData;
using velaryon::core::Result;
using velaryon::logic_widget_interface::ILogicWidget;
using velaryon::plan_widget_interface::IPlanWidgetFactory;
using layout_store_interface::PlacedWidget;

namespace {

/// Style du plan (repris de la maquette : plan_view_style.py).
const QString kPlanViewStyle =
    QStringLiteral("QGraphicsView { border: 1px solid #1a73e8; background: #f7f6ee; }");

constexpr double kSceneHalfExtent = 5000.0;

QPoint mousePos(const QMouseEvent& event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event.position().toPoint();
#else
    return event.pos();
#endif
}

QPoint dropPos(const QDropEvent& event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event.position().toPoint();
#else
    return event.pos();
#endif
}

} // namespace

PlanView::PlanView(PlanViewModel& viewModel,
                   std::shared_ptr<IPlanWidgetFactoryRegistry> factoryRegistry, QWidget* parent)
    : QGraphicsView(parent)
    , m_viewModel(&viewModel)
    , m_factoryRegistry(std::move(factoryRegistry))
{
    setStyleSheet(kPlanViewStyle);
    // Scène possédée par la vue (parent Qt).
    m_scene = new QGraphicsScene(this);
    m_scene->setSceneRect(-kSceneHalfExtent, -kSceneHalfExtent, 2 * kSceneHalfExtent,
                          2 * kSceneHalfExtent);
    setScene(m_scene);

    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::NoDrag);  // navigation verrouillée hors édition
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::NoAnchor);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setAcceptDrops(true);
    viewport()->setAcceptDrops(true);

    connect(&viewModel, &PlanViewModel::widgetAdded, this, &PlanView::onWidgetAdded);
    connect(&viewModel, &PlanViewModel::widgetRemoved, this, &PlanView::onWidgetRemoved);
    connect(&viewModel, &PlanViewModel::geometryChanged, this, &PlanView::onGeometryChanged);
    connect(&viewModel, &PlanViewModel::stackOrderChanged, this, &PlanView::onStackOrderChanged);
    connect(&viewModel, &PlanViewModel::editModeChanged, this, &PlanView::onEditModeChanged);
    connect(&viewModel, &PlanViewModel::layoutReset, this, &PlanView::onLayoutReset);
    connect(&viewModel, &PlanViewModel::displayFrameChanged, this, [this] {
        if (!m_viewModel.isNull() && !m_viewModel->isEditMode()) {
            fitFrame();
        }
    });

    onLayoutReset();
}

PlanViewModel* PlanView::viewModel() const
{
    return m_viewModel.data();
}

QRectF PlanView::visibleSceneRect() const
{
    return mapToScene(viewport()->rect()).boundingRect();
}

// -- synchronisation avec le View-Model ------------------------------------

void PlanView::onWidgetAdded(std::uint64_t id)
{
    if (m_viewModel.isNull() || !m_factoryRegistry) {
        return;
    }
    Result<PlacedWidget, QString> placed{m_viewModel->widget(id)};
    if (placed.is_err()) {
        emit errorOccurred(placed.unwrap_err());
        return;
    }
    Result<std::shared_ptr<IPlanWidgetFactory>, QString> factory{m_factoryRegistry->factory(placed.unwrap().typeId)};
    if (factory.is_err()) {
        emit errorOccurred(factory.unwrap_err());
        return;
    }
    Result<std::unique_ptr<QWidget>, QString> content{factory.unwrap()->createWidget()};
    if (content.is_err()) {
        emit errorOccurred(content.unwrap_err());
        return;
    }

    auto item = std::make_unique<EditableWidgetItem>(std::move(content).unwrap(),
                                                     placed.unwrap().geometry);
    item->setEditMode(m_viewModel->isEditMode());
    connect(item.get(), &EditableWidgetItem::geometryEdited, this,
            [this, id](const QRectF& geometry) {
                if (!m_viewModel.isNull()) {
                    m_viewModel->setGeometry(id, geometry);
                }
            });
    // La scène devient propriétaire de l'item ; la vue ne fait que l'observer.
    m_scene->addItem(item.get());
    m_items[id] = item.release();
    onStackOrderChanged();
}

void PlanView::onWidgetRemoved(std::uint64_t id)
{
    const auto it = m_items.find(id);
    if (it == m_items.end()) {
        return;
    }
    if (!it->second.isNull()) {
        m_scene->removeItem(it->second.data());
        it->second->deleteLater();
    }
    m_items.erase(it);
}

void PlanView::onGeometryChanged(std::uint64_t id)
{
    const auto it = m_items.find(id);
    if (it == m_items.end() || it->second.isNull() || m_viewModel.isNull()) {
        return;
    }
    Result<PlacedWidget, QString> placed{m_viewModel->widget(id)};
    if (placed.is_ok()) {
        it->second->setSceneGeometry(placed.unwrap().geometry);
    }
}

void PlanView::onStackOrderChanged()
{
    if (m_viewModel.isNull()) {
        return;
    }
    const std::vector<PlacedWidget>& widgets{m_viewModel->widgets()};
    for (std::size_t z = 0; z < widgets.size(); ++z) {
        const auto it = m_items.find(widgets[z].id);
        if (it != m_items.end() && !it->second.isNull()) {
            it->second->setZValue(static_cast<double>(z));
        }
    }
}

void PlanView::onEditModeChanged(bool enabled)
{
    if (!enabled && !m_viewModel.isNull()) {
        // Ce qui est visible à la sortie de l'édition devient le cadre à conserver.
        m_viewModel->setDisplayFrame(visibleSceneRect());
    }
    // Déplacement du plan uniquement en mode édition.
    setDragMode(enabled ? QGraphicsView::ScrollHandDrag : QGraphicsView::NoDrag);
    for (auto& [id, item] : m_items) {
        if (!item.isNull()) {
            item->setEditMode(enabled);
        }
    }
}

void PlanView::onLayoutReset()
{
    for (auto& [id, item] : m_items) {
        if (!item.isNull()) {
            m_scene->removeItem(item.data());
            item->deleteLater();
        }
    }
    m_items.clear();
    if (m_viewModel.isNull()) {
        return;
    }
    // Copie des identifiants : onWidgetAdded() relit le View-Model.
    std::vector<std::uint64_t> ids;
    for (const PlacedWidget& placed : m_viewModel->widgets()) {
        ids.push_back(placed.id);
    }
    for (const std::uint64_t id : ids) {
        onWidgetAdded(id);
    }
    if (!m_viewModel->isEditMode()) {
        fitFrame();
    }
}

// -- double-clic et menu contextuel (mode édition) --------------------------

std::optional<std::uint64_t> PlanView::idAt(const QPoint& pos) const
{
    QGraphicsItem* hit = itemAt(pos);
    while (hit != nullptr && dynamic_cast<EditableWidgetItem*>(hit) == nullptr) {
        hit = hit->parentItem();
    }
    if (hit == nullptr) {
        return std::nullopt;
    }
    for (const auto& [id, item] : m_items) {
        if (item.data() == hit) {
            return id;
        }
    }
    return std::nullopt;
}

bool PlanView::isConfigurable(const EditableWidgetItem& item) const
{
    QObject* itemViewModel = item.viewModel();
    return itemViewModel != nullptr && dynamic_cast<ILogicWidget*>(itemViewModel) != nullptr;
}

void PlanView::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (!m_viewModel.isNull() && m_viewModel->isEditMode() && event->button() == Qt::LeftButton) {
        if (const std::optional<std::uint64_t> id{idAt(mousePos(*event))}) {
            QPointer<EditableWidgetItem> item = m_items[*id];
            // Afficheur sans logique : le double-clic ne fait rien.
            if (!item.isNull() && isConfigurable(*item)) {
                emit configureRequested(item);
            }
            event->accept();
            return;
        }
    }
    QGraphicsView::mouseDoubleClickEvent(event);
}

void PlanView::contextMenuEvent(QContextMenuEvent* event)
{
    const std::optional<std::uint64_t> id =
        (!m_viewModel.isNull() && m_viewModel->isEditMode()) ? idAt(event->pos()) : std::nullopt;
    if (!id) {
        event->ignore();
        return;
    }
    QPointer<EditableWidgetItem> item = m_items[*id];
    if (item.isNull()) {
        event->ignore();
        return;
    }
    m_scene->clearSelection();
    item->setSelected(true);

    std::function<void()> configure;
    if (isConfigurable(*item)) {
        configure = [this, item] {
            if (!item.isNull()) {
                emit configureRequested(item);
            }
        };
    }
    std::unique_ptr<QMenu> menu = ItemContextMenu::build(*m_viewModel, *id, std::move(configure), *this);
    menu->exec(event->globalPos());
    event->accept();
}

// -- zoom et clavier --------------------------------------------------------

void PlanView::wheelEvent(QWheelEvent* event)
{
    if (m_viewModel.isNull() || !m_viewModel->isEditMode()) {
        event->ignore();  // zoom / défilement verrouillés hors édition
        return;
    }
    const int delta = event->angleDelta().y();
    if (delta == 0) {
        return;
    }
    const double step = delta > 0 ? ZOOM_STEP : 1.0 / ZOOM_STEP;
    const double current = transform().m11();
    const double target = std::clamp(current * step, ZOOM_MIN, ZOOM_MAX);
    const double factor = target / current;
    scale(factor, factor);
    m_scene->update();  // la taille des poignées dépend du zoom
    event->accept();
}

void PlanView::keyPressEvent(QKeyEvent* event)
{
    if (m_viewModel.isNull() || !m_viewModel->isEditMode()) {
        event->ignore();  // pas de défilement au clavier hors édition
        return;
    }
    QGraphicsView::keyPressEvent(event);
}

// -- glisser-déposer depuis la palette (accepté dans les deux modes) --------

void PlanView::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData() != nullptr && WidgetMimeData::canDecode(*event->mimeData())) {
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void PlanView::dragMoveEvent(QDragMoveEvent* event)
{
    if (event->mimeData() != nullptr && WidgetMimeData::canDecode(*event->mimeData())) {
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void PlanView::dropEvent(QDropEvent* event)
{
    if (m_viewModel.isNull() || event->mimeData() == nullptr) {
        event->ignore();
        return;
    }
    const std::optional<QString> typeId = WidgetMimeData::decode(*event->mimeData());
    if (!typeId) {
        event->ignore();
        return;
    }
    const QPointF center = mapToScene(dropPos(*event));
    Result<std::uint64_t, QString> added{m_viewModel->addWidget(*typeId, center)};
    if (added.is_err()) {
        emit errorOccurred(added.unwrap_err());
        event->ignore();
        return;
    }
    m_scene->clearSelection();
    const auto it = m_items.find(added.unwrap());
    if (it != m_items.end() && !it->second.isNull()) {
        it->second->setSelected(true);
    }
    event->acceptProposedAction();
}

// -- cadre visible / adaptation à la taille de la fenêtre --------------------

void PlanView::fitFrame()
{
    if (m_viewModel.isNull()) {
        return;
    }
    const std::optional<QRectF> frame = m_viewModel->displayFrame();
    const QRect vp = viewport()->rect();
    if (!frame || !frame->isValid() || vp.width() < 1 || vp.height() < 1) {
        return;
    }
    const double s = std::min(vp.width() / frame->width(), vp.height() / frame->height());
    setTransform(QTransform::fromScale(s, s));
    centerOn(frame->center());
    m_scene->update();
}

void PlanView::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent(event);
    if (!m_viewModel.isNull() && !m_viewModel->isEditMode()) {
        fitFrame();  // en édition, le zoom reste celui choisi par l'utilisateur
    }
    emit layoutChanged();
}

void PlanView::showEvent(QShowEvent* event)
{
    QGraphicsView::showEvent(event);
    if (!m_centered) {
        m_centered = true;
        if (!m_viewModel.isNull() && !m_viewModel->displayFrame()) {
            centerOn(0.0, 0.0);
            m_viewModel->setDisplayFrame(visibleSceneRect());
        }
    }
    emit layoutChanged();
}

} // namespace velaryon::plan_window::plan
