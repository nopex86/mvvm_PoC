#pragma once

class QObject;

namespace velaryon::view_model_provider_interface {

/**
 * @brief Contrat commun des vues capables d'exposer leur View-Model.
 *
 * Permet à un code tiers d'obtenir le View-Model d'une vue sans connaître
 * son type concret.
 */
class IViewModelProvider {
public:
    virtual ~IViewModelProvider() = default;

    /**
     * @brief Renvoie le View-Model observé par la vue.
     * @return Vue non propriétaire sur le View-Model, ou nullptr s'il a été
     *         détruit. La durée de vie du View-Model est gérée ailleurs.
     */
    virtual QObject* viewModel() const = 0;

protected:
    IViewModelProvider() = default;
    IViewModelProvider(const IViewModelProvider&) = default;
    IViewModelProvider& operator=(const IViewModelProvider&) = default;
};

} // namespace velaryon::view_model_provider_interface
