#pragma once

#include <cstdint>

#include <QString>

namespace velaryon::logic_pages::state_channel_page {

/// @brief Ligne du groupe d'un canal : une valeur du canal source et sa couleur (copie locale).
struct StateValueRow {
    std::uint64_t stateValueId = 0;  ///< Valeur d'état source (StateValue::id).
    QString label;                   ///< Libellé de la valeur.
    QString color;                   ///< Couleur d'affichage (ex. "#1a73e8").
};

} // namespace velaryon::logic_pages::state_channel_page
