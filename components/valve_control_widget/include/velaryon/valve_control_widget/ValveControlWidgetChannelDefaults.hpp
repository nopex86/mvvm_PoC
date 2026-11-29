#pragma once

#include <cstdint>

namespace velaryon::valve_control_widget {

/**
 * @brief Assignation initiale des canaux d'un nouvel afficheur de vanne.
 *
 * 0 = non assigné. Reconfigurable ensuite depuis la fenêtre de logique.
 */
struct ValveControlWidgetChannelDefaults {
    std::uint64_t positionChannelId = 0;            ///< Canal d'état de la vanne (ex. SV01).
    std::uint64_t openValueId = 0;                  ///< Valeur OUVERTE de ce canal.
    std::uint64_t closedValueId = 0;                ///< Valeur FERMÉE de ce canal.
    std::uint64_t upstreamPressureChannelId = 0;    ///< Pression amont (ex. PS01).
    std::uint64_t downstreamPressureChannelId = 0;  ///< Pression aval (ex. PS03).
    std::uint64_t testChannelId = 0;                ///< Canal d'état de l'essai (TEST).
    std::uint64_t armedValueId = 0;                 ///< Valeur ARMED du canal TEST.
    std::uint64_t fireValueId = 0;                  ///< Valeur FIRE du canal TEST.
};

} // namespace velaryon::valve_control_widget
