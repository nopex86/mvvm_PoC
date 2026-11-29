#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <QObject>
#include <QPointer>
#include <QTimer>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"
#include "velaryon/data_reader_interface/state_data_reader/ICommandEmitter.hpp"
#include "velaryon/data_reader_interface/state_data_reader/IStateChannelReader.hpp"
#include "velaryon/data_reader_interface/state_data_reader/IStateDisplay.hpp"
#include "velaryon/data_reader_interface/telemetry_data_reader/ITelemetryChannelReader.hpp"
#include "velaryon/logic_widget_interface/ILogicWidget.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetChannelDefaults.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetPresentation.hpp"

namespace velaryon::valve_control_widget {

/**
 * @brief View-Model du widget de contrôle de vanne.
 *
 * Canaux d'affichage (fixés par l'afficheur) :
 * - télémétrie « Amont » et « Aval » : ΔP = amont - aval, arrondi au plus grand
 *   des deux `rounding` ;
 * - état « Position » : titre = clé du canal source (ex. « SV01 »), texte et
 *   couleur de la position ; une couleur par valeur du canal source (bleu de la
 *   charte par défaut) ; changer de canal source régénère les couleurs ;
 * - commandes « Ouvrir » (-> OUVERTE) et « Fermer » (-> FERMÉE) : le bouton
 *   propose l'action contraire de la position actuelle ;
 * - état d'afficheur « Essai » (-> TEST), états « Bloqué (armé) » (-> ARMED) et
 *   « Bloqué (tir) » (-> FIRE), rattachés au canal « Essai » : commandes
 *   bloquées, widget grisé.
 * Canal non assigné (id 0) ou sans donnée : « -- » et bouton désactivé.
 *
 * Rafraîchi par le QTimer injecté (30 Hz, partagé par tous les afficheurs, créé
 * par la racine de composition) : refresh() consulte les presenters (lecture
 * asynchrone, thread-safe) et n'émet presentationChanged() que si la
 * présentation a changé. Détruire l'afficheur coupe sa connexion au timer
 * (QObject), qui continue pour les autres.
 * Pas de sauvegarde de la configuration des canaux (hors de ce PoC).
 */
class ValveControlWidgetViewModel : public QObject,
                                    public velaryon::logic_widget_interface::ILogicWidget,
                                    public velaryon::data_reader_interface::telemetry_data_reader::ITelemetryChannelReader,
                                    public velaryon::data_reader_interface::state_data_reader::IStateChannelReader,
                                    public velaryon::data_reader_interface::state_data_reader::ICommandEmitter,
                                    public velaryon::data_reader_interface::state_data_reader::IStateDisplay {
    Q_OBJECT
public:
    using ITelemetryChannelPresenter = velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter;
    using IStateChannelPresenter = velaryon::data_interface::state_data::IStateChannelPresenter;
    using TelemetryChannelParameters = velaryon::data_reader_interface::telemetry_data_reader::TelemetryChannelParameters;
    using StateChannelParameters = velaryon::data_reader_interface::state_data_reader::StateChannelParameters;
    using StateValueParameters = velaryon::data_reader_interface::state_data_reader::StateValueParameters;
    using CommandChannelParameters = velaryon::data_reader_interface::state_data_reader::CommandChannelParameters;
    using DisplayStateChannelParameters = velaryon::data_reader_interface::state_data_reader::DisplayStateChannelParameters;
    using DisplayStateValueParameters = velaryon::data_reader_interface::state_data_reader::DisplayStateValueParameters;

    /// Identifiants des canaux d'affichage de l'afficheur.
    static constexpr std::uint64_t UPSTREAM_CHANNEL = 1;
    static constexpr std::uint64_t DOWNSTREAM_CHANNEL = 2;
    static constexpr std::uint64_t POSITION_CHANNEL = 1;
    static constexpr std::uint64_t OPEN_COMMAND = 1;
    static constexpr std::uint64_t CLOSE_COMMAND = 2;
    static constexpr std::uint64_t TEST_CHANNEL = 1;
    static constexpr std::uint64_t LOCKED_ARMED_STATE = 1;
    static constexpr std::uint64_t LOCKED_FIRE_STATE = 2;

    /// Couleur par défaut des valeurs d'état (bleu de la charte).
    static constexpr char DEFAULT_STATE_COLOR[] = "#1a73e8";

    /**
     * @brief Construit le View-Model et le connecte au timer de rafraîchissement.
     * @param telemetryPresenter Accès à la télémétrie (partagé).
     * @param statePresenter Accès aux états (partagé).
     * @param refreshTimer Timer partagé (30 Hz) ; observé, non possédé.
     * @param defaults Assignation initiale des canaux.
     * @param parent Parent Qt.
     */
    ValveControlWidgetViewModel(std::shared_ptr<ITelemetryChannelPresenter> telemetryPresenter,
                                std::shared_ptr<IStateChannelPresenter> statePresenter, QTimer& refreshTimer,
                                const ValveControlWidgetChannelDefaults& defaults, QObject* parent = nullptr);
    ~ValveControlWidgetViewModel() override = default;

    /// @brief Présentation courante.
    const ValveControlWidgetPresentation& presentation() const;

    // -- ITelemetryChannelReader ---------------------------------------------
    velaryon::core::Result<std::vector<TelemetryChannelParameters>, std::string> getTelemetryChannelParameters() const override;
    velaryon::core::Result<bool, std::string> setTelemetryChannelParameters(const TelemetryChannelParameters& parameters) override;

    // -- IStateChannelReader -------------------------------------------------
    velaryon::core::Result<std::vector<StateChannelParameters>, std::string> getStateChannelParameters() const override;
    velaryon::core::Result<bool, std::string> setStateChannelParameters(const StateChannelParameters& parameters) override;
    velaryon::core::Result<std::vector<StateValueParameters>, std::string> getStateValueParameters() const override;
    velaryon::core::Result<bool, std::string> setStateValueParameters(const StateValueParameters& parameters) override;

    // -- ICommandEmitter -----------------------------------------------------
    velaryon::core::Result<std::vector<CommandChannelParameters>, std::string> getCommandChannelParameters() const override;
    velaryon::core::Result<bool, std::string> setCommandChannelParameters(const CommandChannelParameters& parameters) override;

    // -- IStateDisplay -------------------------------------------------------
    velaryon::core::Result<std::vector<DisplayStateChannelParameters>, std::string>
    getDisplayStateChannelParameters() const override;
    velaryon::core::Result<bool, std::string>
    setDisplayStateChannelParameters(const DisplayStateChannelParameters& parameters) override;
    velaryon::core::Result<std::vector<DisplayStateValueParameters>, std::string>
    getDisplayStateValueParameters() const override;
    velaryon::core::Result<bool, std::string>
    setDisplayStateValueParameters(const DisplayStateValueParameters& parameters) override;

public slots:
    /// Relit les données disponibles et met à jour la présentation.
    void refresh();
    /**
     * Demande la commande proposée par le bouton. L'envoi au banc n'est pas
     * encore couvert par les interfaces : la commande est journalisée.
     */
    void requestCommand();

signals:
    void presentationChanged();

private:
    void regenerateStateValueColors();
    std::optional<std::uint64_t> latestStateValueId(std::uint64_t stateChannelId) const;
    std::optional<double> latestTelemetryValue(std::uint64_t telemetryChannelId) const;
    const CommandChannelParameters* proposedCommand(std::optional<std::uint64_t> positionValueId) const;
    ValveControlWidgetPresentation computePresentation() const;

    /// Presenters partagés avec la racine de composition et les autres afficheurs.
    std::shared_ptr<ITelemetryChannelPresenter> m_telemetryPresenter;
    std::shared_ptr<IStateChannelPresenter> m_statePresenter;
    /// Observé (QPointer), connecté à refresh() ; possédé par la racine de composition.
    QPointer<QTimer> m_refreshTimer;

    std::vector<TelemetryChannelParameters> m_telemetryChannels;
    std::vector<StateChannelParameters> m_stateChannels;
    std::vector<StateValueParameters> m_stateValueColors;
    std::vector<CommandChannelParameters> m_commands;
    std::vector<DisplayStateChannelParameters> m_displayStateChannels;
    std::vector<DisplayStateValueParameters> m_displayStateValues;

    /// Possédée par valeur ; comparée à la nouvelle à chaque rafraîchissement.
    ValveControlWidgetPresentation m_presentation;
};

} // namespace velaryon::valve_control_widget
