#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_reader_interface::state_data_reader {

/// @brief Relie un canal de lecture d'état d'un afficheur à son canal d'état source.
struct StateChannelParameters {
    std::uint64_t displayChannelId = 0;  ///< Canal de lecture de l'afficheur (clé du setter).
    std::string label;                   ///< Libellé du canal de lecture.
    std::uint64_t sourceChannelId = 0;   ///< Canal d'état source (StateChannel::id).
};

} // namespace velaryon::data_reader_interface::state_data_reader
