#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_interface::telemetry_data {

/// @brief Calibration associée à un canal de télémétrie.
struct Calibration {
    std::uint64_t id = 0;                  ///< Identifiant unique.
    std::uint64_t telemetryChannelId = 0;  ///< Canal calibré.
    std::string description;               ///< Description libre.
    std::string fileName;                  ///< Fichier de calibration.
};

} // namespace velaryon::data_interface::telemetry_data
