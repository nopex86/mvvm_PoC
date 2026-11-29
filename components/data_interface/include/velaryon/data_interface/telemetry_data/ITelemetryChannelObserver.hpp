#pragma once

#include <cstdint>

namespace velaryon::data_interface::telemetry_data {

/**
 * @brief Observateur synchrone des échantillons de télémétrie reçus.
 *
 * Réservé aux traitements basse fréquence (journalisation...). Appelé dans
 * le thread émetteur des données : l'implémentation doit être rapide et
 * thread-safe. Les View-Models ne l'utilisent pas (consultation asynchrone).
 * Enregistré par std::weak_ptr : un observer expiré est ignoré.
 */
class ITelemetryChannelObserver {
public:
    virtual ~ITelemetryChannelObserver() = default;

    /**
     * @brief Un nouvel échantillon a été reçu.
     * @param telemetryId Identifiant de l'échantillon (Telemetry::id).
     * @param telemetryChannelId Canal concerné.
     */
    virtual void onTelemetryReceived(std::uint64_t telemetryId, std::uint64_t telemetryChannelId) = 0;

protected:
    ITelemetryChannelObserver() = default;
    ITelemetryChannelObserver(const ITelemetryChannelObserver&) = default;
    ITelemetryChannelObserver& operator=(const ITelemetryChannelObserver&) = default;
};

} // namespace velaryon::data_interface::telemetry_data
