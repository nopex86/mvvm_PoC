#pragma once

#include <string>
#include <vector>

#include "velaryon/core/result.hpp"
#include "velaryon/data_reader_interface/state_data_reader/DisplayStateChannelParameters.hpp"
#include "velaryon/data_reader_interface/state_data_reader/DisplayStateValueParameters.hpp"

namespace velaryon::data_reader_interface::state_data_reader {

/**
 * @brief Capacité d'un afficheur à adapter ses propres états à ceux du banc.
 *
 * Permet par exemple de bloquer le widget quand l'état « test en cours » est
 * émis, ou d'adapter les contrôles aux états réels du banc.
 *
 * Capacité qu'un afficheur peut offrir à la fenêtre de logique : implémentée par
 * le View-Model de l'afficheur, en plus de ILogicWidget ; chaque fabrique de page
 * vérifie (dynamic_cast) les capacités dont elle a besoin. C++ standard
 * (std::string), sans Qt ; utilisée uniquement dans le thread de l'interface
 * (dialog et View-Model) : aucune synchronisation.
 * Les getters renvoient la liste fixée par l'afficheur ; un setter met à jour
 * l'entrée de même clé et renvoie Err si elle n'existe pas (jamais de création).
 */
class IStateDisplay {
public:
    virtual ~IStateDisplay() = default;

    /// @brief Canaux d'état de l'afficheur.
    virtual velaryon::core::Result<std::vector<DisplayStateChannelParameters>, std::string>
    getDisplayStateChannelParameters() const = 0;

    /**
     * @brief Met à jour le canal d'état de même displayChannelId.
     * @return Ok(true), ou Err si ce canal n'existe pas (aucune création).
     */
    virtual velaryon::core::Result<bool, std::string>
    setDisplayStateChannelParameters(const DisplayStateChannelParameters& parameters) = 0;

    /// @brief États de l'afficheur et valeurs d'état source associées.
    virtual velaryon::core::Result<std::vector<DisplayStateValueParameters>, std::string>
    getDisplayStateValueParameters() const = 0;

    /**
     * @brief Met à jour l'état de même displayStateValueId.
     * @return Ok(true), ou Err si cet état n'existe pas (aucune création).
     */
    virtual velaryon::core::Result<bool, std::string>
    setDisplayStateValueParameters(const DisplayStateValueParameters& parameters) = 0;

protected:
    IStateDisplay() = default;
    IStateDisplay(const IStateDisplay&) = default;
    IStateDisplay& operator=(const IStateDisplay&) = default;
};

} // namespace velaryon::data_reader_interface::state_data_reader
