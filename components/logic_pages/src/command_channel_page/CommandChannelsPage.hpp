#pragma once

#include <cstdint>

#include <QPointer>
#include <QWidget>

#include "command_channel_page/CommandChannelsPageViewModel.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageView.hpp"

namespace velaryon::logic_pages::command_channel_page {

/**
 * @brief Page « Command Ch » (maquette : command_channels_page.py).
 *
 * Une ligne (Row) par commande de l'afficheur : libellé, liste des canaux
 * d'état sources (SourceChannelOption), « État commandé » et liste des valeurs
 * du canal choisi (StateValueOption). Reconstruite quand un canal source change.
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class CommandChannelsPage : public velaryon::widget_logic_dialog::page_interface::BasePageView {
    Q_OBJECT
public:
    /**
     * @brief Construit la page.
     * @param viewModel View-Model observé (non possédé).
     * @param parent Parent Qt.
     */
    CommandChannelsPage(CommandChannelsPageViewModel& viewModel, QWidget* parent = nullptr);
    ~CommandChannelsPage() override = default;

signals:
    void sourceChannelSelectionChanged(std::uint64_t commandChannelId, std::uint64_t sourceChannelId);
    void commandedStateChangeRequested(std::uint64_t commandChannelId, std::uint64_t stateValueId);

private:
    void rebuild();

    QPointer<CommandChannelsPageViewModel> m_viewModel;
};

} // namespace velaryon::logic_pages::command_channel_page
