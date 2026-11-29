#pragma once

#include <optional>
#include <vector>

#include <QRectF>

#include "velaryon/plan_window/plan/layout_store_interface/PlacedWidget.hpp"

namespace velaryon::plan_window::plan::layout_store_interface {

/**
 * @brief Disposition sauvegardée d'un plan.
 *
 * La configuration logique de chaque afficheur (canaux...) est gérée par son
 * propre View-Model, pas ici.
 */
struct PlanLayout {
    std::vector<PlacedWidget> widgets;      ///< Afficheurs posés, de l'arrière vers l'avant.
    std::optional<QRectF> displayFrame;     ///< Cadre affiché hors mode édition.
};

} // namespace velaryon::plan_window::plan::layout_store_interface
