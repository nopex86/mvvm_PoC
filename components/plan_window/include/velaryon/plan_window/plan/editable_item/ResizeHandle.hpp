#pragma once

#include <cstddef>

namespace velaryon::plan_window::plan::editable_item {

/// @brief Poignée de redimensionnement d'un item éditable.
enum class ResizeHandle : std::size_t {
    TopLeft,
    Top,
    TopRight,
    Left,
    Right,
    BottomLeft,
    Bottom,
    BottomRight,
};

/// Nombre de poignées.
inline constexpr std::size_t RESIZE_HANDLE_COUNT = 8;

} // namespace velaryon::plan_window::plan::editable_item
