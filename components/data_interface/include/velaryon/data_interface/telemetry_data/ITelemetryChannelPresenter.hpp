#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/telemetry_data/Calibration.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelObserver.hpp"
#include "velaryon/data_interface/telemetry_data/Telemetry.hpp"
#include "velaryon/data_interface/telemetry_data/TelemetryChannel.hpp"
#include "velaryon/data_interface/telemetry_data/TelemetryChannelConstraint.hpp"

namespace velaryon::data_interface::telemetry_data {

/**
 * @brief Accès en lecture aux canaux de télémétrie et à leurs échantillons.
 *
 * Interface en lecture seule. Toutes les méthodes sont appelables depuis
 * n'importe quel thread et renvoient des copies : les View-Models consultent
 * les données de façon asynchrone (pas d'observer côté IHM ; addObserver() est
 * réservé aux traitements synchrones basse fréquence, ex. journalisation).
 * Aucune possession : les implémentations décrivent la leur.
 */
class ITelemetryChannelPresenter {
public:
    virtual ~ITelemetryChannelPresenter() = default;

    /// @brief Canal d'identifiant donné. @return Err si inconnu.
    virtual velaryon::core::Result<TelemetryChannel, std::string>
    getTelemetryChannel(std::uint64_t telemetryChannelId) const = 0;

    /// @brief Contrainte d'identifiant donné. @return Err si inconnue.
    virtual velaryon::core::Result<TelemetryChannelConstraint, std::string>
    getTelemetryChannelConstraint(std::uint64_t telemetryChannelConstraintId) const = 0;

    /// @brief Calibration d'identifiant donné. @return Err si inconnue.
    virtual velaryon::core::Result<Calibration, std::string> getCalibration(std::uint64_t calibrationId) const = 0;

    /// @brief Échantillon d'identifiant donné. @return Err si inconnu ou plus conservé.
    virtual velaryon::core::Result<Telemetry, std::string> getTelemetry(std::uint64_t telemetryId) const = 0;

    /**
     * @brief Échantillon le plus récent (timestamp le plus élevé) d'un canal.
     * @return Err si le canal est inconnu ou ne possède aucun échantillon.
     */
    virtual velaryon::core::Result<Telemetry, std::string>
    getLatestTelemetry(std::uint64_t telemetryChannelId) const = 0;

    /// @brief Tous les canaux de télémétrie, toutes sources confondues (ex. listes de choix de l'IHM).
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string> getAllTelemetryChannelIds() const = 0;

    /// @brief Canaux produits par une source (liste vide si aucun).
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string>
    getTelemetryChannelIds(std::uint64_t sourceId) const = 0;

    /// @brief Contraintes d'un canal. @return Err si canal inconnu.
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string>
    getTelemetryChannelConstraintIds(std::uint64_t telemetryChannelId) const = 0;

    /// @brief Calibrations d'un canal. @return Err si canal inconnu.
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string>
    getCalibrationIds(std::uint64_t telemetryChannelId) const = 0;

    /// @brief Échantillons conservés d'un canal, du plus ancien au plus récent. @return Err si canal inconnu.
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string>
    getTelemetryIds(std::uint64_t telemetryChannelId) const = 0;

    /**
     * @brief Ajoute un observateur synchrone (journalisation...).
     * @return Ok(true), ou Err si l'observateur est nul ou expiré.
     */
    virtual velaryon::core::Result<bool, std::string>
    addObserver(std::weak_ptr<ITelemetryChannelObserver> observer) = 0;

protected:
    ITelemetryChannelPresenter() = default;
    ITelemetryChannelPresenter(const ITelemetryChannelPresenter&) = default;
    ITelemetryChannelPresenter& operator=(const ITelemetryChannelPresenter&) = default;
};

} // namespace velaryon::data_interface::telemetry_data
