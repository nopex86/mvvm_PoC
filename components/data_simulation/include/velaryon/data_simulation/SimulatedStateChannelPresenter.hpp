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
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"

namespace velaryon::data_simulation {

/**
 * @brief Émetteur d'états de test, avec son propre thread.
 *
 * Même fonctionnement que SimulatedTelemetryChannelPresenter : toutes les
 * `period`, un State par canal est ajouté dans le RingBuffer du canal. Le
 * stateValueId est retrouvé à partir de (canal, code renvoyé par le sampler)
 * dans les valeurs fournies ; un code inconnu est ignoré.
 * Ne connaît pas TestBenchScenario : les codes viennent du Sampler fourni.
 *
 * Le thread capture `this` et appelle le Sampler : l'émetteur doit être arrêté
 * (stop() ou destruction) avant tout objet qu'utilise le Sampler.
 */
class SimulatedStateChannelPresenter final : public velaryon::data_interface::state_data::IStateChannelPresenter {
public:
    using StateChannel = velaryon::data_interface::state_data::StateChannel;
    using StateValue = velaryon::data_interface::state_data::StateValue;
    using State = velaryon::data_interface::state_data::State;
    using IStateChannelObserver = velaryon::data_interface::state_data::IStateChannelObserver;
    using IdList = std::vector<std::uint64_t>;
    /// Calcule le code d'état d'un canal à un instant (secondes depuis epoch).
    using Sampler = std::function<std::uint8_t(const StateChannel&, double)>;

    /// Nombre d'états conservés par canal.
    static constexpr std::size_t RING_CAPACITY = 20;

    /**
     * @brief Construit l'émetteur (le thread n'est pas démarré).
     * @param channels Canaux simulés.
     * @param values Valeurs possibles de tous les canaux.
     * @param sampler Fonction d'échantillonnage, appelée dans le thread émetteur.
     * @param period Période d'émission (500 ms = 2 Hz).
     * @param epoch Origine des timestamps.
     */
    SimulatedStateChannelPresenter(std::vector<StateChannel> channels, std::vector<StateValue> values,
                                   Sampler sampler, std::chrono::milliseconds period,
                                   std::chrono::steady_clock::time_point epoch);

    /// Arrête et joint le thread.
    ~SimulatedStateChannelPresenter() override;

    SimulatedStateChannelPresenter(const SimulatedStateChannelPresenter&) = delete;
    SimulatedStateChannelPresenter& operator=(const SimulatedStateChannelPresenter&) = delete;

    /// @brief Démarre le thread émetteur (sans effet s'il tourne déjà).
    void start();

    /// @brief Arrête et joint le thread émetteur (sans effet s'il est arrêté).
    void stop();

    /**
     * @brief Ajoute un état par canal (appelé par le thread, public pour les tests).
     * @param time Timestamp des états (secondes depuis epoch).
     */
    void tick(double time);

    velaryon::core::Result<bool, std::string> addObserver(std::weak_ptr<IStateChannelObserver> observer) override;
    velaryon::core::Result<StateChannel, std::string> getStateChannel(std::uint64_t stateChannelId) const override;
    velaryon::core::Result<StateValue, std::string> getStateValue(std::uint64_t stateValueId) const override;
    velaryon::core::Result<State, std::string> getState(std::uint64_t stateId) const override;
    velaryon::core::Result<State, std::string> getLatestState(std::uint64_t stateChannelId) const override;
    velaryon::core::Result<IdList, std::string> getAllStateChannelIds() const override;
    velaryon::core::Result<IdList, std::string> getStateChannelIds(std::uint64_t sourceId) const override;
    velaryon::core::Result<IdList, std::string> getStateIds(std::uint64_t channelId) const override;
    velaryon::core::Result<IdList, std::string> getStateValueIds(std::uint64_t channelId) const override;

private:
    using Ring = velaryon::core::ring_buffer::RingBuffer<State, RING_CAPACITY>;

    void run();
    std::optional<std::size_t> channelIndex(std::uint64_t stateChannelId) const;
    std::optional<std::uint64_t> stateValueId(std::uint64_t channelId, std::uint8_t valueCode) const;

    const std::vector<StateChannel> m_channels;
    const std::vector<StateValue> m_values;
    const Sampler m_sampler;
    const std::chrono::milliseconds m_period;
    const std::chrono::steady_clock::time_point m_epoch;

    mutable std::shared_mutex m_dataMutex;
    std::vector<Ring> m_rings;
    std::uint64_t m_nextStateId = 1;

    std::mutex m_observersMutex;
    std::vector<std::weak_ptr<IStateChannelObserver>> m_observers;

    std::mutex m_runMutex;
    std::condition_variable m_runCondition;
    bool m_stopRequested = false;
    /// Possédé par valeur ; arrêté et joint par stop(), appelé par le destructeur.
    std::thread m_thread;
};

} // namespace velaryon::data_simulation
