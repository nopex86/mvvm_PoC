#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_reader_interface/state_data_reader/IStateDisplay.hpp"
#include "page_components/SourceChannelOption.hpp"
#include "page_components/StateValueOption.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"

namespace velaryon::logic_pages::display_state_page {

/**
 * @brief View-Model de la page « Display State Ch » : canal source de chaque
 * canal d'état de l'afficheur et valeur source de chacun de ses états.
 *
 * load() lit les paramètres de l'afficheur ; les slots ne modifient qu'une
 * copie locale ; apply() la pousse (d'abord les canaux, puis les états),
 * Annuler l'abandonne. Changer le canal source d'un canal d'afficheur remet
 * ses états à « non assigné ». L'afficheur n'est gardé que sous forme de
 * QPointer : la conversion vers IStateDisplay est refaite à chaque utilisation.
 *
 * Titre : « Display State Ch ».
 * Lit les canaux et valeurs sources via IStateChannelPresenter
 * (getAllStateChannelIds(), getStateChannel(), getStateValueIds(),
 * getStateValue()), indépendamment de la source.
 * presentationChanged() actualise la vue ; errorOccurred(QString) expose les
 * erreurs Result<..., std::string> de l'afficheur et des presenters.
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class DisplayStatePageViewModel : public velaryon::widget_logic_dialog::page_interface::BasePageViewModel {
    Q_OBJECT
public:
    using IStateChannelPresenter = velaryon::data_interface::state_data::IStateChannelPresenter;
    using IStateDisplay = velaryon::data_reader_interface::state_data_reader::IStateDisplay;
    using DisplayStateChannelParameters = velaryon::data_reader_interface::state_data_reader::DisplayStateChannelParameters;
    using DisplayStateValueParameters = velaryon::data_reader_interface::state_data_reader::DisplayStateValueParameters;
    using SourceChannelOption = page_components::SourceChannelOption;
    using StateValueOption = page_components::StateValueOption;

    /**
     * @brief Construit le View-Model et charge les paramètres de l'afficheur.
     * @param stateChannelPresenter Canaux et valeurs sources (toutes sources).
     * @param logicWidget View-Model de l'afficheur édité (observé, non possédé).
     * @param parent Parent Qt.
     */
    DisplayStatePageViewModel(std::shared_ptr<IStateChannelPresenter> stateChannelPresenter, QObject& logicWidget,
                              QObject* parent = nullptr);
    ~DisplayStatePageViewModel() override = default;

    QString title() const override;
    velaryon::core::Result<bool, QString> apply() override;

    /// @brief Relit les paramètres de l'afficheur et la liste des canaux sources.
    void load();

    /// @brief Copie locale des canaux d'état de l'afficheur.
    const std::vector<DisplayStateChannelParameters>& channelParameters() const;

    /// @brief États de l'afficheur rattachés à un canal (copie locale).
    std::vector<DisplayStateValueParameters> valueParameters(std::uint64_t displayChannelId) const;

    /// @brief Canaux d'état sources proposés (premier : « non assigné »).
    const std::vector<SourceChannelOption>& sourceOptions() const;

    /// @brief Valeurs proposées pour un canal source (premier : « non assigné »).
    std::vector<StateValueOption> stateValueOptions(std::uint64_t sourceChannelId) const;

public slots:
    /// Change le canal source (états du canal remis à « non assigné », émet presentationChanged).
    void setSourceChannel(std::uint64_t displayChannelId, std::uint64_t sourceChannelId);
    /// Change la valeur source d'un état de l'afficheur (copie locale).
    void setDisplayStateValue(std::uint64_t displayStateValueId, std::uint64_t sourceStateValueId);

signals:
    void presentationChanged();
    void errorOccurred(const QString& message);

private:
    IStateDisplay* stateDisplay() const;

    std::shared_ptr<IStateChannelPresenter> m_stateChannelPresenter;
    QPointer<QObject> m_logicWidget;
    std::vector<DisplayStateChannelParameters> m_channelParameters;
    std::vector<DisplayStateValueParameters> m_valueParameters;
    std::vector<SourceChannelOption> m_sourceOptions;
};

} // namespace velaryon::logic_pages::display_state_page
