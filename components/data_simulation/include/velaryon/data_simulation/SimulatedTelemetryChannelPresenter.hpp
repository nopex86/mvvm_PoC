#pragma once

#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <thread>
#include <vector>

#include "velaryon/core/result.hpp"
#include "velaryon/core/ring_buffer/RingBuffer.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"

namespace velaryon::data_simulation {

/**
 * @brief Émetteur de télémétrie de test, avec son propre thread.
 *
 * Le thread se comporte comme un futur thread réseau : std::thread avec un
 * drapeau d'arrêt et une condition_variable (std::jthread n'est pas disponible
 * avec libc++ sur macOS). Toutes les `period` (500 ms = 2 Hz), il appelle
 * tick(temps écoulé depuis epoch) : un échantillon par canal est ajouté dans le
 * RingBuffer du canal (RING_CAPACITY emplacements, le plus ancien est écrasé).
 * - Données protégées par un std::shared_mutex : un écrivain (le thread),
 *   lecteurs concurrents (IHM...).
 * - Identifiants croissants, jamais réutilisés : un échantillon écrasé n'est
 *   plus accessible (getTelemetry() renvoie Err).
 * - Observateurs notifiés dans le thread émetteur, après libération du verrou
 *   de données.
 * - Aucune contrainte ni calibration simulée : listes vides, accès unitaire -> Err.
 * - Ne connaît pas TestBenchScenario : les valeurs viennent du Sampler fourni.
 *
 * Le thread capture `this` et appelle le Sampler : l'émetteur doit être arrêté
 * (stop() ou destruction) avant tout objet qu'utilise le Sampler.
 */
class SimulatedTelemetryChannelPresenter final
    : public velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter {
public:
    using TelemetryChannel = velaryon::data_interface::telemetry_data::TelemetryChannel;
    using Telemetry = velaryon::data_interface::telemetry_data::Telemetry;
    using TelemetryChannelConstraint = velaryon::data_interface::telemetry_data::TelemetryChannelConstraint;
    using Calibration = velaryon::data_interface::telemetry_data::Calibration;
    using ITelemetryChannelObserver = velaryon::data_interface::telemetry_data::ITelemetryChannelObserver;
    using IdList = std::vector<std::uint64_t>;
    /// Calcule la valeur d'un canal à un instant (secondes depuis epoch).
    using Sampler = std::function<double(const TelemetryChannel&, double)>;

    /// Nombre d'échantillons conservés par canal.
    static constexpr std::size_t RING_CAPACITY = 20;

    /**
     * @brief Construit l'émetteur (le thread n'est pas démarré).
     * @param channels Canaux simulés.
     * @param sampler Fonction d'échantillonnage, appelée dans le thread émetteur.
     * @param period Période d'émission (500 ms = 2 Hz).
     * @param epoch Origine des timestamps.
     */
    SimulatedTelemetryChannelPresenter(std::vector<TelemetryChannel> channels, Sampler sampler,
                                       std::chrono::milliseconds period,
                                       std::chrono::steady_clock::time_point epoch);

    /// Arrête et joint le thread.
    ~SimulatedTelemetryChannelPresenter() override;

    SimulatedTelemetryChannelPresenter(const SimulatedTelemetryChannelPresenter&) = delete;
    SimulatedTelemetryChannelPresenter& operator=(const SimulatedTelemetryChannelPresenter&) = delete;

    /// @brief Démarre le thread émetteur (sans effet s'il tourne déjà).
    void start();

    /// @brief Arrête et joint le thread émetteur (sans effet s'il est arrêté).
    void stop();

    /**
     * @brief Ajoute un échantillon par canal (appelé par le thread, public pour les tests).
     * @param time Timestamp des échantillons (secondes depuis epoch).
     */
    void tick(double time);

    velaryon::core::Result<TelemetryChannel, std::string> getTelemetryChannel(std::uint64_t telemetryChannelId) const override;
    velaryon::core::Result<TelemetryChannelConstraint, std::string>
    getTelemetryChannelConstraint(std::uint64_t telemetryChannelConstraintId) const override;
    velaryon::core::Result<Calibration, std::string> getCalibration(std::uint64_t calibrationId) const override;
    velaryon::core::Result<Telemetry, std::string> getTelemetry(std::uint64_t telemetryId) const override;
    velaryon::core::Result<Telemetry, std::string> getLatestTelemetry(std::uint64_t telemetryChannelId) const override;
    velaryon::core::Result<IdList, std::string> getAllTelemetryChannelIds() const override;
    velaryon::core::Result<IdList, std::string> getTelemetryChannelIds(std::uint64_t sourceId) const override;
    velaryon::core::Result<IdList, std::string>
    getTelemetryChannelConstraintIds(std::uint64_t telemetryChannelId) const override;
    velaryon::core::Result<IdList, std::string> getCalibrationIds(std::uint64_t telemetryChannelId) const override;
    velaryon::core::Result<IdList, std::string> getTelemetryIds(std::uint64_t telemetryChannelId) const override;
    velaryon::core::Result<bool, std::string> addObserver(std::weak_ptr<ITelemetryChannelObserver> observer) override;

private:
    using Ring = velaryon::core::ring_buffer::RingBuffer<Telemetry, RING_CAPACITY>;

    void run();
    std::optional<std::size_t> channelIndex(std::uint64_t telemetryChannelId) const;

    const std::vector<TelemetryChannel> m_channels;
    const Sampler m_sampler;
    const std::chrono::milliseconds m_period;
    const std::chrono::steady_clock::time_point m_epoch;

    mutable std::shared_mutex m_dataMutex;
    std::vector<Ring> m_rings;
    std::uint64_t m_nextTelemetryId = 1;

    std::mutex m_observersMutex;
    std::vector<std::weak_ptr<ITelemetryChannelObserver>> m_observers;

    std::mutex m_runMutex;
    std::condition_variable m_runCondition;
    bool m_stopRequested = false;
    /// Possédé par valeur ; arrêté et joint par stop(), appelé par le destructeur.
    std::thread m_thread;
};

} // namespace velaryon::data_simulation
