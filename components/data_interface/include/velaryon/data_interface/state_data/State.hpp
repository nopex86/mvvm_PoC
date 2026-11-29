#pragma once

#include <cstdint>

namespace velaryon::data_interface::state_data {

/// @brief État reçu sur un canal à un instant donné.
struct State {
    std::uint64_t id = 0;            ///< Identifiant unique de l'état reçu.
    std::uint64_t channelId = 0;     ///< Canal concerné.
    std::uint64_t stateValueId = 0;  ///< Valeur prise (StateValue::id).
    double timestamp = 0.0;          ///< Secondes depuis l'origine de la session d'acquisition.
};

} // namespace velaryon::data_interface::state_data
