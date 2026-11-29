#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_reader_interface::state_data_reader {

/**
 * @brief Relie une commande d'un afficheur au canal d'état du banc à piloter.
 *
 * Ex. le bouton « Ouvrir » d'une vanne demande la valeur OUVERTE sur le
 * canal de la vanne. L'envoi réel de la commande au banc n'est pas encore
 * couvert (côté data_interface).
 */
struct CommandChannelParameters {
    std::uint64_t commandChannelId = 0;       ///< Commande de l'afficheur (clé du setter).
    std::string label;                        ///< Libellé de la commande.
    std::uint64_t sourceChannelId = 0;        ///< Canal d'état du banc à piloter (StateChannel::id).
    std::uint64_t commandedStateValueId = 0;  ///< Valeur demandée (StateValue::id).
};

} // namespace velaryon::data_reader_interface::state_data_reader
