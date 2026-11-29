#pragma once

#include <cstdint>
#include <functional>
#include <memory>

#include <QMenu>
#include <QWidget>

#include "velaryon/plan_window/plan/PlanViewModel.hpp"

/**
 * @brief Menu contextuel d'un afficheur posé sur le plan (mode édition).
 */
namespace velaryon::plan_window::plan::ItemContextMenu {

/**
 * @brief Construit le menu d'un afficheur.
 *
 * Entrées : « Paramétrer la logique… » (grisée si configure est vide), ordre
 * d'empilement (activées selon les can...() du View-Model) et « Supprimer »
 * (viewModel.removeWidget(id)).
 *
 * @param viewModel View-Model du plan, appelé par les entrées du menu.
 * @param id Afficheur concerné.
 * @param configure Action « Paramétrer la logique… » ; vide = entrée grisée.
 * @param parent Widget au-dessus duquel le menu s'ouvre (non propriétaire).
 * @return Menu possédé par l'appelant, à exécuter avec exec() ; détruit ensuite
 *         (PlanView ne le garde que le temps de exec()).
 */
std::unique_ptr<QMenu> build(PlanViewModel& viewModel, std::uint64_t id,
                             std::function<void()> configure, QWidget& parent);

} // namespace velaryon::plan_window::plan::ItemContextMenu
