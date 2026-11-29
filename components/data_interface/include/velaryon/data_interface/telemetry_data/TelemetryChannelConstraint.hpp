#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_interface::telemetry_data {

/// @brief Plage de valeurs attendue sur un canal de télémétrie.
struct TelemetryChannelConstraint {
    std::uint64_t id = 0;                  ///< Identifiant unique.
    std::uint64_t telemetryChannelId = 0;  ///< Canal contraint.
    double minValue = 0.0;                 ///< Borne basse.
    double maxValue = 0.0;                 ///< Borne haute.
    std::uint8_t severity = 0;             ///< Gravité en cas de dépassement, sur 256 niveaux (0 = la plus faible).
    double validFrom = 0.0;                ///< Début de validité (secondes de session).
    double validTo = 0.0;                  ///< Fin de validité (secondes de session).
    std::string description;               ///< Description libre.
};

} // namespace velaryon::data_interface::telemetry_data
