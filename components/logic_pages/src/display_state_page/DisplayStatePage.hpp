#pragma once

#include <cstdint>

#include <QPointer>
#include <QWidget>

#include "display_state_page/DisplayStatePageViewModel.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageView.hpp"

namespace velaryon::logic_pages::display_state_page {

/**
 * @brief Page « Display State Ch » (maquette : display_state_page.py).
 *
 * Un groupe repliable (CollapsibleGroup) par canal d'état de l'afficheur ;
 * en-tête : libellé (190 px) + liste des canaux sources ; lignes : une par état
 * de l'afficheur rattaché à ce canal (displayChannelId) : libellé (190 px) +
 * liste des valeurs du canal source (StateValueOption). Reconstruite quand un
 * canal source change.
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class DisplayStatePage : public velaryon::widget_logic_dialog::page_interface::BasePageView {
    Q_OBJECT
public:
    /// Largeur des libellés de la page (maquette : HEADER_W).
    static constexpr int LABEL_WIDTH = 190;

    /**
     * @brief Construit la page.
     * @param viewModel View-Model observé (non possédé).
     * @param parent Parent Qt.
     */
    DisplayStatePage(DisplayStatePageViewModel& viewModel, QWidget* parent = nullptr);
    ~DisplayStatePage() override = default;

signals:
    void sourceChannelSelectionChanged(std::uint64_t displayChannelId, std::uint64_t sourceChannelId);
    void displayStateValueChangeRequested(std::uint64_t displayStateValueId, std::uint64_t sourceStateValueId);

private:
    void rebuild();

    QPointer<DisplayStatePageViewModel> m_viewModel;
};

} // namespace velaryon::logic_pages::display_state_page
