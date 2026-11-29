#pragma once

#include <cstdint>
#include <vector>

#include "velaryon/plan_window/plan/layout_store_interface/PlacedWidget.hpp"

/**
 * @brief Ordre d'empilement des afficheurs posés.
 *
 * Fonctions pures sur la liste (index 0 = arrière-plan), sans objet
 * graphique : testables unitairement. « Avancer / reculer d'un cran » passe
 * l'afficheur chevauchant (selon PlacedWidget::geometry) le plus proche. Les fonctions de modification renvoient false si rien n'a
 * changé (identifiant inconnu ou déjà en place).
 */
namespace velaryon::plan_window::plan::StackOrder {

using PlacedWidgetList = std::vector<layout_store_interface::PlacedWidget>;

bool bringToFront(PlacedWidgetList& widgets, std::uint64_t id);
bool sendToBack(PlacedWidgetList& widgets, std::uint64_t id);
bool bringForward(PlacedWidgetList& widgets, std::uint64_t id);
bool sendBackward(PlacedWidgetList& widgets, std::uint64_t id);

bool canBringToFront(const PlacedWidgetList& widgets, std::uint64_t id);
bool canSendToBack(const PlacedWidgetList& widgets, std::uint64_t id);
bool canBringForward(const PlacedWidgetList& widgets, std::uint64_t id);
bool canSendBackward(const PlacedWidgetList& widgets, std::uint64_t id);

} // namespace velaryon::plan_window::plan::StackOrder
