#pragma once

#include <string>
#include <vector>

#include "velaryon/core/result.hpp"
#include "velaryon/data_reader_interface/state_data_reader/StateChannelParameters.hpp"
#include "velaryon/data_reader_interface/state_data_reader/StateValueParameters.hpp"

namespace velaryon::data_reader_interface::state_data_reader {

/**
 * @brief Capacité d'un afficheur à lire des canaux d'état et à colorer leurs valeurs.
 *
 * Capacité qu'un afficheur peut offrir à la fenêtre de logique : implémentée par
 * le View-Model de l'afficheur, en plus de ILogicWidget ; chaque fabrique de page
 * vérifie (dynamic_cast) les capacités dont elle a besoin. C++ standard
 * (std::string), sans Qt ; utilisée uniquement dans le thread de l'interface
 * (dialog et View-Model) : aucune synchronisation.
 * Les getters renvoient la liste fixée par l'afficheur ; un setter met à jour
 * l'entrée de même clé et renvoie Err si elle n'existe pas (jamais de création).
 */
class IStateChannelReader {
public:
    virtual ~IStateChannelReader() = default;

    /// @brief Canaux de lecture d'état fixés par l'afficheur.
    virtual velaryon::core::Result<std::vector<StateChannelParameters>, std::string> getStateChannelParameters() const = 0;

    /**
     * @brief Met à jour le canal de lecture de même displayChannelId.
     * @return Ok(true), ou Err si ce canal n'existe pas (aucune création).
     */
    virtual velaryon::core::Result<bool, std::string> setStateChannelParameters(const StateChannelParameters& parameters) = 0;

    /// @brief Couleurs d'affichage des valeurs d'état.
    virtual velaryon::core::Result<std::vector<StateValueParameters>, std::string> getStateValueParameters() const = 0;

    /**
     * @brief Met à jour la couleur de la valeur de même stateValueId.
     * @return Ok(true), ou Err si cette valeur n'existe pas (aucune création).
     */
    virtual velaryon::core::Result<bool, std::string> setStateValueParameters(const StateValueParameters& parameters) = 0;

protected:
    IStateChannelReader() = default;
    IStateChannelReader(const IStateChannelReader&) = default;
    IStateChannelReader& operator=(const IStateChannelReader&) = default;
};

} // namespace velaryon::data_reader_interface::state_data_reader
