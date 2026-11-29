#include "velaryon/data_simulation/TestBenchScenario.hpp"

#include <algorithm>
#include <cmath>

namespace velaryon::data_simulation {

namespace {

// Instants de la séquence (secondes dans le cycle).
constexpr double kArmedStart = 8.0;
constexpr double kFireStart = 12.0;
constexpr double kSafingStart = 22.0;
constexpr double kStandbyEnd = 28.0;

constexpr double kTwoPi = 6.283185307179586;

/// Position dans le cycle, dans [0, CYCLE_DURATION).
double cycleTime(double time)
{
    const double t = std::fmod(time, TestBenchScenario::CYCLE_DURATION);
    return t < 0.0 ? t + TestBenchScenario::CYCLE_DURATION : t;
}

/// Réponse du premier ordre : part de `from` à `start` et tend vers `to`.
double firstOrder(double from, double to, double start, double t, double tau)
{
    if (t <= start) {
        return from;
    }
    return to + (from - to) * std::exp(-(t - start) / tau);
}

/// Pression d'un réservoir : pressurisé en ARMED, se vide pendant FIRE, dépressurisé en SAFING.
double tankPressure(double t, double nominal)
{
    constexpr double kVented = 5.0;
    constexpr double kStandby = 0.75;  // fraction de la pression nominale en STANDBY
    const double standby = kStandby * nominal;
    if (t < kArmedStart) {
        return firstOrder(kVented, standby, 0.0, t, 2.0);
    }
    if (t < kFireStart) {
        return firstOrder(firstOrder(kVented, standby, 0.0, kArmedStart, 2.0), nominal, kArmedStart, t, 1.0);
    }
    const double atFire = firstOrder(firstOrder(kVented, standby, 0.0, kArmedStart, 2.0), nominal,
                                     kArmedStart, kFireStart, 1.0);
    constexpr double kDrop = 0.15;  // perte relative pendant le tir
    if (t < kSafingStart) {
        return atFire - kDrop * nominal * (t - kFireStart) / (kSafingStart - kFireStart);
    }
    const double atSafing = atFire - kDrop * nominal;
    return firstOrder(atSafing, kVented, kSafingStart, t, 1.5);
}

/// Pression en aval d'une vanne ouverte pendant FIRE.
double firePressure(double t, double target, double delay, double tau)
{
    const double start = kFireStart + delay;
    if (t < start) {
        return 0.0;
    }
    if (t < kSafingStart) {
        return firstOrder(0.0, target, start, t, tau);
    }
    const double atClose = firstOrder(0.0, target, start, kSafingStart, tau);
    return firstOrder(atClose, 0.0, kSafingStart, t, tau);
}

/// Légère ondulation déterministe, propre à chaque capteur (simule le bruit).
double ripple(double time, double phase, double amplitude)
{
    return amplitude * (std::sin(kTwoPi * 1.7 * time + phase) + 0.5 * std::sin(kTwoPi * 3.1 * time + 2.0 * phase));
}

} // namespace

double TestBenchScenario::pressureAt(const std::string& channelKey, double time) const
{
    const double t = cycleTime(time);
    double pressure = 0.0;
    double phase = 0.0;
    if (channelKey == "PS01") {  // réservoir LOX
        pressure = tankPressure(t, 40.0);
        phase = 0.3;
    } else if (channelKey == "PS02") {  // réservoir carburant
        pressure = tankPressure(t, 38.0);
        phase = 1.1;
    } else if (channelKey == "PS03") {  // injecteur LOX
        pressure = firePressure(t, 25.0, 0.0, 0.5);
        phase = 1.9;
    } else if (channelKey == "PS04") {  // injecteur carburant
        pressure = firePressure(t, 22.0, 0.1, 0.5);
        phase = 2.6;
    } else if (channelKey == "PS05") {  // chambre de combustion
        pressure = firePressure(t, 18.0, 0.3, 1.0);
        phase = 3.4;
    } else {
        return 0.0;
    }
    return std::max(0.0, pressure + ripple(time, phase, 0.12));
}

std::uint8_t TestBenchScenario::stateCodeAt(const std::string& channelKey, double time) const
{
    const double t = cycleTime(time);
    const bool firing = t >= kFireStart && t < kSafingStart;
    const bool safing = t >= kSafingStart && t < kStandbyEnd;

    if (channelKey == "SV01" || channelKey == "SV02" || channelKey == "SV03") {
        return firing ? VALVE_OPEN : VALVE_CLOSED;
    }
    if (channelKey == "SV04") {
        return safing ? VALVE_OPEN : VALVE_CLOSED;
    }
    if (channelKey == "TEST") {
        if (t < kArmedStart) {
            return TEST_STANDBY;
        }
        if (t < kFireStart) {
            return TEST_ARMED;
        }
        if (firing) {
            return TEST_FIRE;
        }
        if (safing) {
            return TEST_SAFING;
        }
        return TEST_STANDBY;
    }
    return 0;
}

} // namespace velaryon::data_simulation
