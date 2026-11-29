#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_reader_interface::state_data_reader {

/**
 * @brief Couleur d'affichage d'une valeur d'état.
 *
 * Inséparable des canaux d'état dans une IHM industrielle : portée par la
 * même capacité (IStateChannelReader).
 */
struct StateValueParameters {
    std::uint64_t stateValueId = 0;  ///< Valeur d'état (StateValue::id, clé du setter).
    std::string color;               ///< Couleur d'affichage (ex. "#1a73e8").
};

} // namespace velaryon::data_reader_interface::state_data_reader
