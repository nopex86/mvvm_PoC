#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_interface::state_data {

/// @brief Canal d'état (ex. une vanne, l'état de l'essai).
struct StateChannel {
    std::uint64_t id = 0;        ///< Identifiant unique du canal.
    std::uint64_t sourceId = 0;  ///< Source qui produit ce canal.
    std::string key;             ///< Clé courte et stable (ex. "SV01").
    std::string label;           ///< Libellé lisible.
    std::string description;     ///< Description libre.
};

} // namespace velaryon::data_interface::state_data
