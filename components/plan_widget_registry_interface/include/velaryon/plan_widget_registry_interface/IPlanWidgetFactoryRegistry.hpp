#pragma once

#include <memory>
#include <vector>

#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/plan_widget_interface/IPlanWidgetFactory.hpp"

namespace velaryon::plan_widget_registry_interface {

/**
 * @brief Accès en lecture seule au registre des fabriques d'afficheurs.
 *
 * Utilisé par la palette (liste) et par le plan (recherche par typeId).
 * L'enregistrement n'est pas exposé ici : il passe par
 * IPlanWidgetFactoryRegistrar, réservé aux façades d'assemblage des afficheurs.
 * Aucune possession : l'implémentation décrit la sienne.
 */
class IPlanWidgetFactoryRegistry {
public:
    using IPlanWidgetFactory = velaryon::plan_widget_interface::IPlanWidgetFactory;

    virtual ~IPlanWidgetFactoryRegistry() = default;

    /// @brief Fabriques enregistrées, dans l'ordre d'enregistrement (ordre de la palette).
    virtual std::vector<std::shared_ptr<IPlanWidgetFactory>> factories() const = 0;

    /**
     * @brief Recherche la fabrique d'un type d'afficheur.
     * @param typeId Identifiant du type.
     * @return Ok(fabrique) ou Err(message) si le typeId est inconnu (ex. plan
     *         sauvegardé avec un afficheur retiré depuis).
     */
    virtual velaryon::core::Result<std::shared_ptr<IPlanWidgetFactory>, QString>
    factory(const QString& typeId) const = 0;

protected:
    IPlanWidgetFactoryRegistry() = default;
    IPlanWidgetFactoryRegistry(const IPlanWidgetFactoryRegistry&) = default;
    IPlanWidgetFactoryRegistry& operator=(const IPlanWidgetFactoryRegistry&) = default;
};

} // namespace velaryon::plan_widget_registry_interface
