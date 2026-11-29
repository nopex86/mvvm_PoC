#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_interface::telemetry_data {

/// @brief Canal de télémétrie (ex. un capteur de pression).
struct TelemetryChannel {
    std::uint64_t id = 0;        ///< Identifiant unique du canal.
    std::uint64_t sourceId = 0;  ///< Source qui produit ce canal.
    std::string key;             ///< Clé courte et stable (ex. "PS01").
    std::string label;           ///< Libellé lisible.
    std::string unit;            ///< Unité des valeurs (ex. "bar").
    std::string description;     ///< Description libre.
};

} // namespace velaryon::data_interface::telemetry_data
