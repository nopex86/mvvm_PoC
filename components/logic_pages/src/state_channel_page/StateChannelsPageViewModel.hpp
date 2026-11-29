#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_reader_interface/state_data_reader/IStateChannelReader.hpp"
#include "page_components/SourceChannelOption.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"
#include "state_channel_page/StateValueRow.hpp"

namespace velaryon::logic_pages::state_channel_page {

/**
 * @brief View-Model de la page « State Ch » : canal source de chaque canal
 * d'état de l'afficheur et couleur de chaque valeur.
 *
 * load() lit les paramètres de l'afficheur ; les slots ne modifient qu'une
 * copie locale ; apply() la pousse (d'abord les canaux, puis les couleurs),
 * Annuler l'abandonne. L'afficheur n'est gardé que sous forme de QPointer :
 * la conversion vers IStateChannelReader est refaite à chaque utilisation.
 *
 * Titre : « State Ch ».
 * Lit les canaux et valeurs sources via IStateChannelPresenter
 * (getAllStateChannelIds(), getStateChannel(), getStateValueIds(),
 * getStateValue()), indépendamment de la source.
 * stateValueRows() : valeurs du canal source choisi ; une valeur sans couleur
 * connue prend le bleu de la charte.
 * apply() : d'abord setStateChannelParameters() (l'afficheur peut alors
 * régénérer ses couleurs), puis setStateValueParameters() pour chaque valeur
 * affichée.
 * presentationChanged() actualise la vue ; errorOccurred(QString) expose les
 * erreurs Result<..., std::string> de l'afficheur et des presenters.
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class StateChannelsPageViewModel : public velaryon::widget_logic_dialog::page_interface::BasePageViewModel {
    Q_OBJECT
public:
    using IStateChannelPresenter = velaryon::data_interface::state_data::IStateChannelPresenter;
    using IStateChannelReader = velaryon::data_reader_interface::state_data_reader::IStateChannelReader;
    using StateChannelParameters = velaryon::data_reader_interface::state_data_reader::StateChannelParameters;
    using StateValueParameters = velaryon::data_reader_interface::state_data_reader::StateValueParameters;
    using SourceChannelOption = page_components::SourceChannelOption;

    /// Couleur d'une valeur sans couleur connue (bleu de la charte).
    static constexpr char DEFAULT_COLOR[] = "#1a73e8";

    /**
     * @brief Construit le View-Model et charge les paramètres de l'afficheur.
     * @param stateChannelPresenter Canaux et valeurs sources (toutes sources).
     * @param logicWidget View-Model de l'afficheur édité (observé, non possédé).
     * @param parent Parent Qt.
     */
    StateChannelsPageViewModel(std::shared_ptr<IStateChannelPresenter> stateChannelPresenter,
                               QObject& logicWidget, QObject* parent = nullptr);
    ~StateChannelsPageViewModel() override = default;

    QString title() const override;
    velaryon::core::Result<bool, QString> apply() override;

    /// @brief Relit les paramètres de l'afficheur et la liste des canaux sources.
    void load();

    /// @brief Copie locale des paramètres des canaux d'état.
    const std::vector<StateChannelParameters>& channelParameters() const;

    /// @brief Canaux sources proposés (premier : « non assigné »).
    const std::vector<SourceChannelOption>& sourceOptions() const;

    /**
     * @brief Valeurs du canal source choisi pour un canal d'état, avec leur couleur.
     * @param displayChannelId Canal d'état de l'afficheur.
     */
    std::vector<StateValueRow> stateValueRows(std::uint64_t displayChannelId) const;

public slots:
    /// Change le canal source (émet presentationChanged : les lignes changent).
    void setSourceChannel(std::uint64_t displayChannelId, std::uint64_t sourceChannelId);
    /// Change la couleur d'une valeur (copie locale).
    void setStateValueColor(std::uint64_t stateValueId, const QString& color);

signals:
    void presentationChanged();
    void errorOccurred(const QString& message);

private:
    IStateChannelReader* reader() const;

    std::shared_ptr<IStateChannelPresenter> m_stateChannelPresenter;
    QPointer<QObject> m_logicWidget;
    std::vector<StateChannelParameters> m_channelParameters;
    std::vector<StateValueParameters> m_colors;
    std::vector<SourceChannelOption> m_sourceOptions;
};

} // namespace velaryon::logic_pages::state_channel_page
