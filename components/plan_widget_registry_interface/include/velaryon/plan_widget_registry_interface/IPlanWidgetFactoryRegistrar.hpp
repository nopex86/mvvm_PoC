#pragma once

#include <memory>

#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/plan_widget_interface/IPlanWidgetFactory.hpp"

namespace velaryon::plan_widget_registry_interface {

/**
 * @brief Accès en écriture au registre des fabriques d'afficheurs.
 *
 * Séparé de IPlanWidgetFactoryRegistry (lecture) : la palette et le plan ne
 * font que lire, seules les façades d'assemblage des afficheurs (appelées par
 * la racine de composition) enregistrent des fabriques.
 */
class IPlanWidgetFactoryRegistrar {
public:
    using IPlanWidgetFactory = velaryon::plan_widget_interface::IPlanWidgetFactory;

    virtual ~IPlanWidgetFactoryRegistrar() = default;

    /**
     * @brief Enregistre la fabrique d'un afficheur.
     * @param factory Fabrique partagée avec l'appelant.
     * @return Ok(true), ou Err(message) si la fabrique est nulle ou si son
     *         typeId est déjà enregistré.
     */
    virtual velaryon::core::Result<bool, QString> registerFactory(std::shared_ptr<IPlanWidgetFactory> factory) = 0;

protected:
    IPlanWidgetFactoryRegistrar() = default;
    IPlanWidgetFactoryRegistrar(const IPlanWidgetFactoryRegistrar&) = default;
    IPlanWidgetFactoryRegistrar& operator=(const IPlanWidgetFactoryRegistrar&) = default;
};

} // namespace velaryon::plan_widget_registry_interface
