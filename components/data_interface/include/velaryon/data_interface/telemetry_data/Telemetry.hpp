#pragma once

#include <cstdint>

namespace velaryon::data_interface::telemetry_data {

/// @brief Échantillon de télémétrie.
struct Telemetry {
    std::uint64_t id = 0;                  ///< Identifiant unique de l'échantillon.
    std::uint64_t telemetryChannelId = 0;  ///< Canal concerné.
    double value = 0.0;                    ///< Valeur, dans l'unité du canal.
    double timestamp = 0.0;                ///< Secondes depuis l'origine de la session d'acquisition.
};

} // namespace velaryon::data_interface::telemetry_data
