#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_reader_interface::state_data_reader {

/// @brief Relie un canal d'état propre à l'afficheur à un canal d'état source.
struct DisplayStateChannelParameters {
    std::uint64_t displayChannelId = 0;  ///< Canal d'état de l'afficheur (clé du setter).
    std::string label;                   ///< Libellé du canal d'état de l'afficheur.
    std::uint64_t sourceChannelId = 0;   ///< Canal d'état source (StateChannel::id).
};

} // namespace velaryon::data_reader_interface::state_data_reader
