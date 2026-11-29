#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_reader_interface::state_data_reader {

/// @brief Attribue un état de l'afficheur, rattaché à un de ses canaux d'état, à une valeur du canal source.
struct DisplayStateValueParameters {
    std::uint64_t displayStateValueId = 0;  ///< État de l'afficheur (clé du setter).
    std::uint64_t displayChannelId = 0;     ///< Canal d'état de l'afficheur auquel l'état est rattaché.
    std::string label;                      ///< Libellé de l'état de l'afficheur.
    std::uint64_t stateValueId = 0;         ///< Valeur d'état source (StateValue::id).
};

} // namespace velaryon::data_reader_interface::state_data_reader
