#pragma once

#include <cstdint>
#include <string>

namespace velaryon::data_simulation {

/**
 * @brief Comportement simulé d'un banc d'essai de moteur-fusée à ergols liquides.
 *
 * Sans état mutable (fonctions pures du temps) : partageable entre threads
 * sans verrou. Ne décrit pas les canaux : il répond à partir de leur clé.
 *
 * Séquence en boucle (CYCLE_DURATION) : TEST = STANDBY 0-8 s, ARMED 8-12 s,
 * FIRE 12-22 s (SV01-SV03 ouvertes), SAFING 22-28 s (SV04 ouverte),
 * STANDBY 28-30 s. ABORT n'est pas utilisé dans la séquence nominale.
 *
 * Pressions (bar) : réponse du premier ordre aux ouvertures de vannes, plus une
 * légère ondulation déterministe (bruit reproductible).
 *
 * Clés reconnues : PS01-PS05 (pressions en bar), SV01-SV04 (FERMÉE = 0,
 * OUVERTE = 1), TEST (STANDBY = 0, ARMED = 1, FIRE = 2, SAFING = 3,
 * ABORT = 4). Clé inconnue : pression 0, code 0.
 */
class TestBenchScenario {
public:
    /// Durée d'un cycle de la séquence, en secondes.
    static constexpr double CYCLE_DURATION = 30.0;

    /// Codes des canaux de vanne.
    static constexpr std::uint8_t VALVE_CLOSED = 0;
    static constexpr std::uint8_t VALVE_OPEN = 1;

    /// Codes du canal TEST.
    static constexpr std::uint8_t TEST_STANDBY = 0;
    static constexpr std::uint8_t TEST_ARMED = 1;
    static constexpr std::uint8_t TEST_FIRE = 2;
    static constexpr std::uint8_t TEST_SAFING = 3;
    static constexpr std::uint8_t TEST_ABORT = 4;

    /**
     * @brief Pression d'un capteur à un instant donné.
     * @param channelKey Clé du canal (PS01...PS05).
     * @param time Secondes depuis l'origine de la session.
     * @return Pression en bar (>= 0), 0 pour une clé inconnue.
     */
    double pressureAt(const std::string& channelKey, double time) const;

    /**
     * @brief Code d'état d'un canal à un instant donné.
     * @param channelKey Clé du canal (SV01...SV04, TEST).
     * @param time Secondes depuis l'origine de la session.
     * @return Code de la valeur d'état, 0 pour une clé inconnue.
     */
    std::uint8_t stateCodeAt(const std::string& channelKey, double time) const;
};

} // namespace velaryon::data_simulation
