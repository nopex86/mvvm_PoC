#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_reader_interface::telemetry_data_reader {

/// @brief Relie un canal d'affichage de télémétrie d'un afficheur à son canal source.
struct TelemetryChannelParameters {
    std::uint64_t displayChannelId = 0;  ///< Canal d'affichage de l'afficheur (clé du setter).
    std::string label;                   ///< Libellé du canal d'affichage.
    std::uint64_t sourceChannelId = 0;   ///< Canal de télémétrie source (TelemetryChannel::id).
    std::uint8_t rounding = 0;           ///< Nombre de chiffres après la virgule.
};

} // namespace velaryon::data_reader_interface::telemetry_data_reader
