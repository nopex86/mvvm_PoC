#pragma once

#include <memory>
#include <vector>

#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewFactory.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewModelFactory.hpp"

/**
 * @file LogicPages.hpp
 * @brief Façade d'assemblage des pages de la fenêtre de logique (ADR-0018).
 */
namespace velaryon::logic_pages {

/// Fabriques des pages, dans l'ordre d'affichage du dialog.
struct PageFactories {
    std::vector<std::shared_ptr<velaryon::widget_logic_dialog::page_interface::IPageViewModelFactory>>
        viewModelFactories;
    std::vector<std::shared_ptr<velaryon::widget_logic_dialog::page_interface::IPageViewFactory>> viewFactories;
};

/**
 * @brief Crée les fabriques des quatre pages : canaux d'état, canaux de
 *        télémétrie, canaux de commande, affichage d'état.
 *
 * Chaque page n'apparaît ensuite dans le dialog que si l'afficheur paramétré
 * en a la capacité.
 * @param statePresenter Canaux d'état (pages State, Command, Display State).
 * @param telemetryPresenter Canaux de télémétrie (page Telemetry).
 */
PageFactories createPageFactories(
    std::shared_ptr<velaryon::data_interface::state_data::IStateChannelPresenter> statePresenter,
    std::shared_ptr<velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter> telemetryPresenter);

} // namespace velaryon::logic_pages
