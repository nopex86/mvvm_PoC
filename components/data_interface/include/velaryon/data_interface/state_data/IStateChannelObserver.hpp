#pragma once

#include <cstdint>

namespace velaryon::data_interface::state_data {

/**
 * @brief Observateur synchrone des états reçus.
 *
 * Réservé aux traitements basse fréquence (journalisation...). Appelé dans
 * le thread émetteur des données : l'implémentation doit être rapide et
 * thread-safe. Les View-Models ne l'utilisent pas (consultation asynchrone).
 * Enregistré par std::weak_ptr : un observer expiré est ignoré.
 */
class IStateChannelObserver {
public:
    virtual ~IStateChannelObserver() = default;

    /**
     * @brief Un nouvel état a été reçu.
     * @param stateId Identifiant de l'état (State::id).
     * @param stateChannelId Canal concerné.
     */
    virtual void onStateReceived(std::uint64_t stateId, std::uint64_t stateChannelId) = 0;

protected:
    IStateChannelObserver() = default;
    IStateChannelObserver(const IStateChannelObserver&) = default;
    IStateChannelObserver& operator=(const IStateChannelObserver&) = default;
};

} // namespace velaryon::data_interface::state_data
