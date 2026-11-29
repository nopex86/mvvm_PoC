#pragma once

#include <cstdint>

#include <QPointer>
#include <QString>
#include <QWidget>

#include "velaryon/widget_logic_dialog/page_interface/BasePageView.hpp"
#include "state_channel_page/StateChannelsPageViewModel.hpp"

class QPushButton;

namespace velaryon::logic_pages::state_channel_page {

/**
 * @brief Page « State Ch » (maquette : state_channels_page.py).
 *
 * Un groupe repliable par canal d'état de l'afficheur ; en-tête : libellé +
 * liste des canaux sources ; lignes : une par valeur du canal source
 * (libellé + bouton de couleur ouvrant un QColorDialog). Reconstruite quand
 * le canal source change (presentationChanged() -> rebuild()).
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class StateChannelsPage : public velaryon::widget_logic_dialog::page_interface::BasePageView {
    Q_OBJECT
public:
    /**
     * @brief Construit la page.
     * @param viewModel View-Model observé (non possédé).
     * @param parent Parent Qt.
     */
    StateChannelsPage(StateChannelsPageViewModel& viewModel, QWidget* parent = nullptr);
    ~StateChannelsPage() override = default;

signals:
    void sourceChannelSelectionChanged(std::uint64_t displayChannelId, std::uint64_t sourceChannelId);
    void stateValueColorChangeRequested(std::uint64_t stateValueId, const QString& color);

private:
    void rebuild();
    void chooseColor(QPushButton& button, std::uint64_t stateValueId, const QString& label);

    QPointer<StateChannelsPageViewModel> m_viewModel;
};

} // namespace velaryon::logic_pages::state_channel_page
