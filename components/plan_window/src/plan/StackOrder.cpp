#include "plan/StackOrder.hpp"

#include <algorithm>
#include <iterator>
#include <optional>

namespace velaryon::plan_window::plan::StackOrder {

namespace {

std::optional<std::size_t> indexOf(const PlacedWidgetList& widgets, std::uint64_t id)
{
    const auto it = std::find_if(widgets.begin(), widgets.end(),
                                 [id](const auto& widget) { return widget.id == id; });
    if (it == widgets.end()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(std::distance(widgets.begin(), it));
}

/// Index du plus proche afficheur qui chevauche celui d'index i, au-dessus ou en dessous.
std::optional<std::size_t> overlappingIndex(const PlacedWidgetList& widgets, std::size_t i, bool above)
{
    const QRectF& geometry{widgets[i].geometry};
    if (above) {
        for (std::size_t j = i + 1; j < widgets.size(); ++j) {
            if (widgets[j].geometry.intersects(geometry)) {
                return j;
            }
        }
    } else {
        for (std::size_t j = i; j-- > 0;) {
            if (widgets[j].geometry.intersects(geometry)) {
                return j;
            }
        }
    }
    return std::nullopt;
}

/// Déplace l'élément d'index from vers l'index to (après retrait).
void moveTo(PlacedWidgetList& widgets, std::size_t from, std::size_t to)
{
    layout_store_interface::PlacedWidget widget{widgets[from]};
    widgets.erase(widgets.begin() + static_cast<std::ptrdiff_t>(from));
    widgets.insert(widgets.begin() + static_cast<std::ptrdiff_t>(to), std::move(widget));
}

} // namespace

bool canBringToFront(const PlacedWidgetList& widgets, std::uint64_t id)
{
    const std::optional<std::size_t> i{indexOf(widgets, id)};
    return i && *i + 1 < widgets.size();
}

bool canSendToBack(const PlacedWidgetList& widgets, std::uint64_t id)
{
    const std::optional<std::size_t> i{indexOf(widgets, id)};
    return i && *i > 0;
}

bool canBringForward(const PlacedWidgetList& widgets, std::uint64_t id)
{
    const std::optional<std::size_t> i{indexOf(widgets, id)};
    return i && overlappingIndex(widgets, *i, true).has_value();
}

bool canSendBackward(const PlacedWidgetList& widgets, std::uint64_t id)
{
    const std::optional<std::size_t> i{indexOf(widgets, id)};
    return i && overlappingIndex(widgets, *i, false).has_value();
}

bool bringToFront(PlacedWidgetList& widgets, std::uint64_t id)
{
    if (!canBringToFront(widgets, id)) {
        return false;
    }
    moveTo(widgets, *indexOf(widgets, id), widgets.size() - 1);
    return true;
}

bool sendToBack(PlacedWidgetList& widgets, std::uint64_t id)
{
    if (!canSendToBack(widgets, id)) {
        return false;
    }
    moveTo(widgets, *indexOf(widgets, id), 0);
    return true;
}

bool bringForward(PlacedWidgetList& widgets, std::uint64_t id)
{
    const std::optional<std::size_t> i{indexOf(widgets, id)};
    if (!i) {
        return false;
    }
    const std::optional<std::size_t> j{overlappingIndex(widgets, *i, true)};
    if (!j) {
        return false;
    }
    // Après retrait, l'afficheur chevauchant passe à j - 1 : insérer en j
    // place l'afficheur juste au-dessus de lui.
    moveTo(widgets, *i, *j);
    return true;
}

bool sendBackward(PlacedWidgetList& widgets, std::uint64_t id)
{
    const std::optional<std::size_t> i{indexOf(widgets, id)};
    if (!i) {
        return false;
    }
    const std::optional<std::size_t> j{overlappingIndex(widgets, *i, false)};
    if (!j) {
        return false;
    }
    moveTo(widgets, *i, *j);
    return true;
}

} // namespace velaryon::plan_window::plan::StackOrder
