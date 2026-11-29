#pragma once

#include <chrono>
#include <cstdint>
#include <memory>
#include <vector>

#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"

/**
 * @file SimulatedBench.hpp
 * @brief Façade d'assemblage du banc simulé (ADR-0018).
 *
 * La racine de composition démarre le banc avec startSimulatedBench() et ne
 * voit ensuite que les interfaces de data_interface : passer au banc réel
 * revient à remplacer cet appel.
 */
namespace velaryon::data_simulation {

/// Description d'un banc simulé : canaux, valeurs d'état et cadence d'émission.
struct BenchConfiguration {
    std::vector<velaryon::data_interface::telemetry_data::TelemetryChannel> telemetryChannels;
    std::vector<velaryon::data_interface::state_data::StateChannel> stateChannels;
    std::vector<velaryon::data_interface::state_data::StateValue> stateValues;
    /// Période d'émission des deux émetteurs (500 ms = 2 Hz).
    std::chrono::milliseconds emissionPeriod{500};
};

/// Banc simulé démarré : ses émetteurs, vus par leurs interfaces.
struct SimulatedBench {
    std::shared_ptr<velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter> telemetryPresenter;
    std::shared_ptr<velaryon::data_interface::state_data::IStateChannelPresenter> statePresenter;
};

/// Identifiants des canaux du banc par défaut.
namespace bench_channel {
inline constexpr std::uint64_t PS01 = 1001;
inline constexpr std::uint64_t PS02 = 1002;
inline constexpr std::uint64_t PS03 = 1003;
inline constexpr std::uint64_t PS04 = 1004;
inline constexpr std::uint64_t PS05 = 1005;
inline constexpr std::uint64_t SV01 = 2001;
inline constexpr std::uint64_t SV02 = 2002;
inline constexpr std::uint64_t SV03 = 2003;
inline constexpr std::uint64_t SV04 = 2004;
inline constexpr std::uint64_t TEST = 2005;
} // namespace bench_channel

/**
 * @brief Banc par défaut : source unique « banc simulé » (sourceId = 1), émission à 2 Hz.
 *
 * - Télémétrie (bar) : PS01 réservoir LOX, PS02 réservoir carburant, PS03 injecteur
 *   LOX, PS04 injecteur carburant, PS05 chambre de combustion.
 * - États : SV01 vanne LOX principale, SV02 vanne carburant principale, SV03 vanne
 *   d'allumeur, SV04 vanne de purge (FERMÉE = 0 / OUVERTE = 1) ; TEST, état de
 *   l'essai (STANDBY = 0, ARMED = 1, FIRE = 2, SAFING = 3, ABORT = 4).
 *
 * Compromis : les clés des canaux (PS01...) doivent correspondre à celles que
 * reconnaît TestBenchScenario ; ce n'est vérifié qu'à l'exécution (clé inconnue :
 * pression 0, code 0).
 */
BenchConfiguration defaultBenchConfiguration();

/**
 * @brief Crée le scénario d'essai et les deux émetteurs, puis démarre leurs threads.
 *
 * Le scénario (std::shared_ptr<const TestBenchScenario>) est capturé par les
 * fonctions d'échantillonnage des deux émetteurs, qui partagent la même origine
 * des temps (epoch) ; il vit donc aussi longtemps qu'eux.
 * @param configuration Canaux et cadence du banc.
 * @return Les émetteurs démarrés ; leurs threads s'arrêtent à la destruction
 *         du dernier shared_ptr qui les référence.
 */
SimulatedBench startSimulatedBench(const BenchConfiguration& configuration);

/**
 * @brief Identifiant de la valeur de code `code` du canal `channelId`.
 * @return L'identifiant, ou 0 si le canal n'a pas cette valeur.
 */
std::uint64_t stateValueIdOf(const std::vector<velaryon::data_interface::state_data::StateValue>& values,
                             std::uint64_t channelId, std::uint8_t code);

} // namespace velaryon::data_simulation
