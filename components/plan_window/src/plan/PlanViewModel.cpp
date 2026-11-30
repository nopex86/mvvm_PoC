#include "velaryon/plan_window/plan/PlanViewModel.hpp"

#include <algorithm>
#include <utility>

#include "plan/StackOrder.hpp"

namespace velaryon::plan_window::plan {

using velaryon::core::Result;
using layout_store_interface::PlanLayout;
using velaryon::plan_widget_interface::IPlanWidgetFactory;

PlanViewModel::PlanViewModel(std::shared_ptr<IPlanWidgetFactoryRegistry> factoryRegistry,
                             std::shared_ptr<IPlanLayoutStore> layoutStore, QObject* parent)
    : QObject(parent)
    , m_factoryRegistry(std::move(factoryRegistry))
    , m_layoutStore(std::move(layoutStore))
{
}

const std::vector<PlanViewModel::PlacedWidget>& PlanViewModel::widgets() const
{
    return m_widgets;
}

Result<PlanViewModel::PlacedWidget, QString> PlanViewModel::widget(std::uint64_t id) const
{
    for (const PlacedWidget& placed : m_widgets) {
        if (placed.id == id) {
            return Result<PlacedWidget, QString>(velaryon::core::ok_tag, placed);
        }
    }
    return Result<PlacedWidget, QString>(velaryon::core::err_tag,
                                         tr("Afficheur inconnu : %1").arg(id));
}

std::optional<QRectF> PlanViewModel::displayFrame() const
{
    return m_displayFrame;
}

bool PlanViewModel::isEditMode() const
{
    return m_editMode;
}

Result<std::uint64_t, QString> PlanViewModel::addWidget(const QString& typeId, const QPointF& center)
{
    using IdResult = Result<std::uint64_t, QString>;
    if (!m_factoryRegistry) {
        return IdResult(velaryon::core::err_tag, tr("Aucun registre d'afficheurs."));
    }
    Result<std::shared_ptr<IPlanWidgetFactory>, QString> factory{m_factoryRegistry->factory(typeId)};
    if (factory.is_err()) {
        return IdResult(velaryon::core::err_tag, factory.unwrap_err());
    }
    const QSizeF size = factory.unwrap()->defaultSize();
    PlacedWidget placed;
    placed.id = m_nextId++;
    placed.typeId = typeId;
    placed.geometry = QRectF(center.x() - size.width() / 2.0, center.y() - size.height() / 2.0,
                             size.width(), size.height());
    m_widgets.push_back(placed);  // au premier plan
    emit widgetAdded(placed.id);
    return IdResult(velaryon::core::ok_tag, placed.id);
}

void PlanViewModel::removeWidget(std::uint64_t id)
{
    const auto it = std::find_if(m_widgets.begin(), m_widgets.end(),
                                 [id](const PlacedWidget& placed) { return placed.id == id; });
    if (it == m_widgets.end()) {
        return;
    }
    m_widgets.erase(it);
    emit widgetRemoved(id);
}

void PlanViewModel::setGeometry(std::uint64_t id, const QRectF& geometry)
{
    PlacedWidget* placed = find(id);
    if (placed == nullptr || placed->geometry == geometry) {
        return;
    }
    placed->geometry = geometry;
    emit geometryChanged(id);
}

bool PlanViewModel::canBringToFront(std::uint64_t id) const
{
    return StackOrder::canBringToFront(m_widgets, id);
}

bool PlanViewModel::canSendToBack(std::uint64_t id) const
{
    return StackOrder::canSendToBack(m_widgets, id);
}

bool PlanViewModel::canBringForward(std::uint64_t id) const
{
    return StackOrder::canBringForward(m_widgets, id);
}

bool PlanViewModel::canSendBackward(std::uint64_t id) const
{
    return StackOrder::canSendBackward(m_widgets, id);
}

void PlanViewModel::bringToFront(std::uint64_t id)
{
    if (StackOrder::bringToFront(m_widgets, id)) {
        emit stackOrderChanged();
    }
}

void PlanViewModel::sendToBack(std::uint64_t id)
{
    if (StackOrder::sendToBack(m_widgets, id)) {
        emit stackOrderChanged();
    }
}

void PlanViewModel::bringForward(std::uint64_t id)
{
    if (StackOrder::bringForward(m_widgets, id)) {
        emit stackOrderChanged();
    }
}

void PlanViewModel::sendBackward(std::uint64_t id)
{
    if (StackOrder::sendBackward(m_widgets, id)) {
        emit stackOrderChanged();
    }
}

void PlanViewModel::setEditMode(bool enabled)
{
    if (m_editMode == enabled) {
        return;
    }
    m_editMode = enabled;
    emit editModeChanged(enabled);
}

void PlanViewModel::setDisplayFrame(const QRectF& frame)
{
    if (m_displayFrame && *m_displayFrame == frame) {
        return;
    }
    m_displayFrame = frame;
    emit displayFrameChanged();
}

Result<bool, QString> PlanViewModel::load()
{
    if (!m_layoutStore) {
        return Result<bool, QString>(velaryon::core::err_tag, tr("Aucun support de sauvegarde du plan."));
    }
    Result<PlanLayout, QString> loaded{m_layoutStore->load()};
    if (loaded.is_err()) {
        return Result<bool, QString>(velaryon::core::err_tag, loaded.unwrap_err());
    }
    PlanLayout layout = std::move(loaded).unwrap();
    m_widgets = std::move(layout.widgets);
    m_displayFrame = layout.displayFrame;
    m_nextId = 1;
    for (const PlacedWidget& placed : m_widgets) {
        m_nextId = std::max(m_nextId, placed.id + 1);
    }
    emit layoutReset();
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

Result<bool, QString> PlanViewModel::save()
{
    if (!m_layoutStore) {
        return Result<bool, QString>(velaryon::core::err_tag, tr("Aucun support de sauvegarde du plan."));
    }
    PlanLayout layout;
    layout.widgets = m_widgets;
    layout.displayFrame = m_displayFrame;
    return m_layoutStore->save(layout);
}

PlanViewModel::PlacedWidget* PlanViewModel::find(std::uint64_t id)
{
    const auto it = std::find_if(m_widgets.begin(), m_widgets.end(),
                                 [id](const PlacedWidget& placed) { return placed.id == id; });
    return it != m_widgets.end() ? &*it : nullptr;
}

} // namespace velaryon::plan_window::plan
