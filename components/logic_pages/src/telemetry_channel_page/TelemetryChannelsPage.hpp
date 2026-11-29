#pragma once

#include <cstdint>

#include <QPointer>
#include <QWidget>

#include "velaryon/widget_logic_dialog/page_interface/BasePageView.hpp"
#include "telemetry_channel_page/TelemetryChannelsPageViewModel.hpp"

namespace velaryon::logic_pages::telemetry_channel_page {

/**
 * @brief Page « Telemetry Ch » (maquette : telemetry_channels_page.py).
 *
 * Une ligne (Row) par canal d'affichage de l'afficheur : libellé, liste des
 * canaux sources (SourceChannelOption), « Arrondi : » et un QSpinBox (0 à 6)
 * au style du dialog.
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class TelemetryChannelsPage : public velaryon::widget_logic_dialog::page_interface::BasePageView {
    Q_OBJECT
public:
    /// Arrondi maximal proposé.
    static constexpr int MAX_ROUNDING = 6;

    /**
     * @brief Construit la page.
     * @param viewModel View-Model observé (non possédé).
     * @param parent Parent Qt.
     */
    TelemetryChannelsPage(TelemetryChannelsPageViewModel& viewModel, QWidget* parent = nullptr);
    ~TelemetryChannelsPage() override = default;

signals:
    void sourceChannelSelectionChanged(std::uint64_t displayChannelId, std::uint64_t sourceChannelId);
    void roundingChangeRequested(std::uint64_t displayChannelId, std::uint8_t decimals);

private:
    void build();

    QPointer<TelemetryChannelsPageViewModel> m_viewModel;
};

} // namespace velaryon::logic_pages::telemetry_channel_page
