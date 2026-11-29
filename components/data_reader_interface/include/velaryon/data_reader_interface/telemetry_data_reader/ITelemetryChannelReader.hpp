#pragma once

#include <string>
#include <vector>

#include "velaryon/core/result.hpp"
#include "velaryon/data_reader_interface/telemetry_data_reader/TelemetryChannelParameters.hpp"

namespace velaryon::data_reader_interface::telemetry_data_reader {

/**
 * @brief Capacité d'un afficheur à lire des canaux de télémétrie.
 *
 * Capacité qu'un afficheur peut offrir à la fenêtre de logique : implémentée par
 * le View-Model de l'afficheur, en plus de ILogicWidget ; chaque fabrique de page
 * vérifie (dynamic_cast) les capacités dont elle a besoin. C++ standard
 * (std::string), sans Qt ; utilisée uniquement dans le thread de l'interface
 * (dialog et View-Model) : aucune synchronisation.
 * Les getters renvoient la liste fixée par l'afficheur ; un setter met à jour
 * l'entrée de même clé et renvoie Err si elle n'existe pas (jamais de création).
 */
class ITelemetryChannelReader {
public:
    virtual ~ITelemetryChannelReader() = default;

    /// @brief Canaux d'affichage de télémétrie fixés par l'afficheur.
    virtual velaryon::core::Result<std::vector<TelemetryChannelParameters>, std::string>
    getTelemetryChannelParameters() const = 0;

    /**
     * @brief Met à jour le canal d'affichage de même displayChannelId.
     * @return Ok(true), ou Err si ce canal d'affichage n'existe pas (aucune création).
     */
    virtual velaryon::core::Result<bool, std::string>
    setTelemetryChannelParameters(const TelemetryChannelParameters& parameters) = 0;

protected:
    ITelemetryChannelReader() = default;
    ITelemetryChannelReader(const ITelemetryChannelReader&) = default;
    ITelemetryChannelReader& operator=(const ITelemetryChannelReader&) = default;
};

} // namespace velaryon::data_reader_interface::telemetry_data_reader
