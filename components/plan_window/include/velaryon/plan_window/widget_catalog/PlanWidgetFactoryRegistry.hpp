#pragma once

#include <memory>
#include <vector>

#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistrar.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistry.hpp"

namespace velaryon::plan_window::widget_catalog {

/**
 * @brief Registre des fabriques d'afficheurs posables sur le plan.
 *
 * Rempli via IPlanWidgetFactoryRegistrar par les façades d'assemblage des
 * afficheurs, puis consulté en lecture seule via IPlanWidgetFactoryRegistry.
 */
class PlanWidgetFactoryRegistry final : public velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry,
                                        public velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistrar {
public:
    using IPlanWidgetFactory = velaryon::plan_widget_interface::IPlanWidgetFactory;

    PlanWidgetFactoryRegistry() = default;

    /**
     * @brief Enregistre la fabrique d'un afficheur.
     * @param factory Fabrique partagée avec la façade d'assemblage qui l'a créée.
     * @return Ok(true), ou Err(message) si la fabrique est nulle ou si son
     *         typeId est déjà enregistré.
     */
    velaryon::core::Result<bool, QString> registerFactory(std::shared_ptr<IPlanWidgetFactory> factory) override;

    std::vector<std::shared_ptr<IPlanWidgetFactory>> factories() const override;

    velaryon::core::Result<std::shared_ptr<IPlanWidgetFactory>, QString>
    factory(const QString& typeId) const override;

private:
    /// Fabriques partagées, dans l'ordre d'enregistrement (ordre de la palette).
    std::vector<std::shared_ptr<IPlanWidgetFactory>> m_factories;
};

} // namespace velaryon::plan_window::widget_catalog
