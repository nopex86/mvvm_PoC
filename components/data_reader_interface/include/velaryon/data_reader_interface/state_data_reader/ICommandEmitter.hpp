#pragma once

#include <string>
#include <vector>

#include "velaryon/core/result.hpp"
#include "velaryon/data_reader_interface/state_data_reader/CommandChannelParameters.hpp"

namespace velaryon::data_reader_interface::state_data_reader {

/**
 * @brief Capacité d'un afficheur à émettre des commandes d'état vers le banc.
 *
 * Ne porte que la configuration des commandes : l'envoi réel au banc n'est
 * pas encore couvert (côté data_interface).
 *
 * Capacité qu'un afficheur peut offrir à la fenêtre de logique : implémentée par
 * le View-Model de l'afficheur, en plus de ILogicWidget ; chaque fabrique de page
 * vérifie (dynamic_cast) les capacités dont elle a besoin. C++ standard
 * (std::string), sans Qt ; utilisée uniquement dans le thread de l'interface
 * (dialog et View-Model) : aucune synchronisation.
 * Les getters renvoient la liste fixée par l'afficheur ; un setter met à jour
 * l'entrée de même clé et renvoie Err si elle n'existe pas (jamais de création).
 */
class ICommandEmitter {
public:
    virtual ~ICommandEmitter() = default;

    /// @brief Commandes fixées par l'afficheur.
    virtual velaryon::core::Result<std::vector<CommandChannelParameters>, std::string> getCommandChannelParameters() const = 0;

    /**
     * @brief Met à jour la commande de même commandChannelId.
     * @return Ok(true), ou Err si cette commande n'existe pas (aucune création).
     */
    virtual velaryon::core::Result<bool, std::string>
    setCommandChannelParameters(const CommandChannelParameters& parameters) = 0;

protected:
    ICommandEmitter() = default;
    ICommandEmitter(const ICommandEmitter&) = default;
    ICommandEmitter& operator=(const ICommandEmitter&) = default;
};

} // namespace velaryon::data_reader_interface::state_data_reader
