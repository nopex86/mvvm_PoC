#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_interface::state_data {

/// @brief Valeur possible d'un canal d'état (ex. OUVERTE / FERMÉE).
struct StateValue {
    std::uint64_t id = 0;         ///< Identifiant unique de la valeur.
    std::uint64_t channelId = 0;  ///< Canal auquel la valeur appartient.
    std::uint8_t valueCode = 0;   ///< Code transmis par la source.
    std::string label;            ///< Libellé lisible.
};

} // namespace velaryon::data_interface::state_data
