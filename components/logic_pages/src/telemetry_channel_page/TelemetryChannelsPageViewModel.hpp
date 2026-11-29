#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"
#include "velaryon/data_reader_interface/telemetry_data_reader/ITelemetryChannelReader.hpp"
#include "page_components/SourceChannelOption.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"

namespace velaryon::logic_pages::telemetry_channel_page {

/**
 * @brief View-Model de la page « Telemetry Ch » : canal source et arrondi
 * de chaque canal d'affichage de télémétrie de l'afficheur.
 *
 * load() lit les paramètres de l'afficheur ; les slots ne modifient qu'une
 * copie locale ; apply() la pousse (Appliquer / OK), Annuler l'abandonne.
 * L'afficheur n'est gardé que sous forme de QPointer : la conversion vers
 * ITelemetryChannelReader est refaite à chaque utilisation.
 *
 * Titre : « Telemetry Ch ».
 * Lit les canaux sources via ITelemetryChannelPresenter
 * (getAllTelemetryChannelIds(), getTelemetryChannel()), indépendamment de la source.
 * presentationChanged() actualise la vue ; errorOccurred(QString) expose les
 * erreurs Result<..., std::string> de l'afficheur et des presenters.
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class TelemetryChannelsPageViewModel : public velaryon::widget_logic_dialog::page_interface::BasePageViewModel {
    Q_OBJECT
public:
    using ITelemetryChannelPresenter = velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter;
    using ITelemetryChannelReader = velaryon::data_reader_interface::telemetry_data_reader::ITelemetryChannelReader;
    using TelemetryChannelParameters = velaryon::data_reader_interface::telemetry_data_reader::TelemetryChannelParameters;
    using SourceChannelOption = page_components::SourceChannelOption;

    /**
     * @brief Construit le View-Model et charge les paramètres de l'afficheur.
     * @param telemetryChannelPresenter Liste des canaux sources (toutes sources).
     * @param logicWidget View-Model de l'afficheur édité (observé, non possédé).
     * @param parent Parent Qt.
     */
    TelemetryChannelsPageViewModel(std::shared_ptr<ITelemetryChannelPresenter> telemetryChannelPresenter,
                                   QObject& logicWidget, QObject* parent = nullptr);
    ~TelemetryChannelsPageViewModel() override = default;

    QString title() const override;
    velaryon::core::Result<bool, QString> apply() override;

    /// @brief Relit les paramètres de l'afficheur et la liste des canaux sources.
    void load();

    /// @brief Copie locale des paramètres des canaux d'affichage.
    const std::vector<TelemetryChannelParameters>& channelParameters() const;

    /// @brief Canaux sources proposés (premier : « non assigné »).
    const std::vector<SourceChannelOption>& sourceOptions() const;

public slots:
    void setSourceChannel(std::uint64_t displayChannelId, std::uint64_t sourceChannelId);
    void setRounding(std::uint64_t displayChannelId, std::uint8_t decimals);

signals:
    void presentationChanged();
    void errorOccurred(const QString& message);

private:
    ITelemetryChannelReader* reader() const;
    TelemetryChannelParameters* find(std::uint64_t displayChannelId);

    std::shared_ptr<ITelemetryChannelPresenter> m_telemetryChannelPresenter;
    QPointer<QObject> m_logicWidget;
    std::vector<TelemetryChannelParameters> m_channelParameters;
    std::vector<SourceChannelOption> m_sourceOptions;
};

} // namespace velaryon::logic_pages::telemetry_channel_page
