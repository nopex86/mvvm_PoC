#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelObserver.hpp"
#include "velaryon/data_interface/state_data/State.hpp"
#include "velaryon/data_interface/state_data/StateChannel.hpp"
#include "velaryon/data_interface/state_data/StateValue.hpp"

namespace velaryon::data_interface::state_data {

/**
 * @brief Accès en lecture aux canaux d'état et aux états reçus.
 *
 * Interface en lecture seule. Toutes les méthodes sont appelables depuis
 * n'importe quel thread et renvoient des copies : les View-Models consultent
 * les données de façon asynchrone (pas d'observer côté IHM ; addObserver() est
 * réservé aux traitements synchrones basse fréquence, ex. journalisation).
 * Aucune possession : les implémentations décrivent la leur.
 */
class IStateChannelPresenter {
public:
    virtual ~IStateChannelPresenter() = default;

    /**
     * @brief Ajoute un observateur synchrone (journalisation...).
     * @return Ok(true), ou Err si l'observateur est nul ou expiré.
     */
    virtual velaryon::core::Result<bool, std::string> addObserver(std::weak_ptr<IStateChannelObserver> observer) = 0;

    /// @brief Canal d'identifiant donné. @return Err si inconnu.
    virtual velaryon::core::Result<StateChannel, std::string> getStateChannel(std::uint64_t stateChannelId) const = 0;

    /// @brief Valeur d'état d'identifiant donné. @return Err si inconnue.
    virtual velaryon::core::Result<StateValue, std::string> getStateValue(std::uint64_t stateValueId) const = 0;

    /// @brief État reçu d'identifiant donné. @return Err si inconnu ou plus conservé.
    virtual velaryon::core::Result<State, std::string> getState(std::uint64_t stateId) const = 0;

    /**
     * @brief État le plus récent (timestamp le plus élevé) d'un canal.
     * @return Err si le canal est inconnu ou ne possède aucun état.
     */
    virtual velaryon::core::Result<State, std::string> getLatestState(std::uint64_t stateChannelId) const = 0;

    /// @brief Tous les canaux d'état, toutes sources confondues (ex. listes de choix de l'IHM,
    ///        indépendantes de la source).
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string> getAllStateChannelIds() const = 0;

    /// @brief Canaux produits par une source (liste vide si aucun).
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string>
    getStateChannelIds(std::uint64_t sourceId) const = 0;

    /// @brief États conservés d'un canal, du plus ancien au plus récent. @return Err si canal inconnu.
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string>
    getStateIds(std::uint64_t channelId) const = 0;

    /// @brief Valeurs possibles d'un canal. @return Err si canal inconnu.
    virtual velaryon::core::Result<std::vector<std::uint64_t>, std::string>
    getStateValueIds(std::uint64_t channelId) const = 0;

protected:
    IStateChannelPresenter() = default;
    IStateChannelPresenter(const IStateChannelPresenter&) = default;
    IStateChannelPresenter& operator=(const IStateChannelPresenter&) = default;
};

} // namespace velaryon::data_interface::state_data
