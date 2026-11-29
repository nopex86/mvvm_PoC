#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_reader_interface/state_data_reader/ICommandEmitter.hpp"
#include "page_components/SourceChannelOption.hpp"
#include "page_components/StateValueOption.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"

namespace velaryon::logic_pages::command_channel_page {

/**
 * @brief View-Model de la page « Command Ch » : canal d'état du banc piloté
 * et valeur demandée par chaque commande de l'afficheur.
 *
 * load() lit les paramètres de l'afficheur ; les slots ne modifient qu'une
 * copie locale ; apply() la pousse (Appliquer / OK), Annuler l'abandonne.
 * Changer le canal source d'une commande remet sa valeur à « non assigné ».
 * L'afficheur n'est gardé que sous forme de QPointer : la conversion vers
 * ICommandEmitter est refaite à chaque utilisation.
 *
 * Titre : « Command Ch ».
 * Lit les canaux et valeurs sources via IStateChannelPresenter
 * (getAllStateChannelIds(), getStateChannel(), getStateValueIds(),
 * getStateValue()), indépendamment de la source.
 * presentationChanged() actualise la vue ; errorOccurred(QString) expose les
 * erreurs Result<..., std::string> de l'afficheur et des presenters.
 * La vue et le View-Model de la page appartiennent à la fenêtre de logique
 * (parent Qt passé aux fabriques).
 */
class CommandChannelsPageViewModel : public velaryon::widget_logic_dialog::page_interface::BasePageViewModel {
    Q_OBJECT
public:
    using IStateChannelPresenter = velaryon::data_interface::state_data::IStateChannelPresenter;
    using ICommandEmitter = velaryon::data_reader_interface::state_data_reader::ICommandEmitter;
    using CommandChannelParameters = velaryon::data_reader_interface::state_data_reader::CommandChannelParameters;
    using SourceChannelOption = page_components::SourceChannelOption;
    using StateValueOption = page_components::StateValueOption;

    /**
     * @brief Construit le View-Model et charge les paramètres de l'afficheur.
     * @param stateChannelPresenter Canaux et valeurs sources (toutes sources).
     * @param logicWidget View-Model de l'afficheur édité (observé, non possédé).
     * @param parent Parent Qt.
     */
    CommandChannelsPageViewModel(std::shared_ptr<IStateChannelPresenter> stateChannelPresenter,
                                 QObject& logicWidget, QObject* parent = nullptr);
    ~CommandChannelsPageViewModel() override = default;

    QString title() const override;
    velaryon::core::Result<bool, QString> apply() override;

    /// @brief Relit les commandes de l'afficheur et la liste des canaux sources.
    void load();

    /// @brief Copie locale des commandes.
    const std::vector<CommandChannelParameters>& commandParameters() const;

    /// @brief Canaux d'état sources proposés (premier : « non assigné »).
    const std::vector<SourceChannelOption>& sourceOptions() const;

    /// @brief Valeurs proposées pour un canal source (premier : « non assigné »).
    std::vector<StateValueOption> stateValueOptions(std::uint64_t sourceChannelId) const;

public slots:
    /// Change le canal piloté (valeur remise à « non assigné », émet presentationChanged).
    void setSourceChannel(std::uint64_t commandChannelId, std::uint64_t sourceChannelId);
    /// Change la valeur demandée (copie locale).
    void setCommandedState(std::uint64_t commandChannelId, std::uint64_t stateValueId);

signals:
    void presentationChanged();
    void errorOccurred(const QString& message);

private:
    ICommandEmitter* emitter() const;
    CommandChannelParameters* find(std::uint64_t commandChannelId);

    std::shared_ptr<IStateChannelPresenter> m_stateChannelPresenter;
    QPointer<QObject> m_logicWidget;
    std::vector<CommandChannelParameters> m_commandParameters;
    std::vector<SourceChannelOption> m_sourceOptions;
};

} // namespace velaryon::logic_pages::command_channel_page
