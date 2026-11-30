#include "velaryon/plan_window/widget_catalog/PlanWidgetFactoryRegistry.hpp"

#include <QObject>

#include <utility>

namespace velaryon::plan_window::widget_catalog {

using velaryon::core::Result;

Result<bool, QString>
PlanWidgetFactoryRegistry::registerFactory(std::shared_ptr<IPlanWidgetFactory> factory)
{
    if (!factory) {
        return Result<bool, QString>(velaryon::core::err_tag,
                                     QObject::tr("Fabrique d'afficheur nulle."));
    }
    const QString typeId = factory->typeId();
    for (const std::shared_ptr<IPlanWidgetFactory>& registered : m_factories) {
        if (registered->typeId() == typeId) {
            return Result<bool, QString>(
                velaryon::core::err_tag, QObject::tr("Type d'afficheur déjà enregistré : %1").arg(typeId));
        }
    }
    m_factories.push_back(std::move(factory));
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

std::vector<std::shared_ptr<PlanWidgetFactoryRegistry::IPlanWidgetFactory>>
PlanWidgetFactoryRegistry::factories() const
{
    return m_factories;
}

Result<std::shared_ptr<PlanWidgetFactoryRegistry::IPlanWidgetFactory>, QString>
PlanWidgetFactoryRegistry::factory(const QString& typeId) const
{
    using FactoryResult = Result<std::shared_ptr<IPlanWidgetFactory>, QString>;
    for (const std::shared_ptr<IPlanWidgetFactory>& registered : m_factories) {
        if (registered->typeId() == typeId) {
            return FactoryResult(velaryon::core::ok_tag, registered);
        }
    }
    return FactoryResult(velaryon::core::err_tag, QObject::tr("Type d'afficheur inconnu : %1").arg(typeId));
}

} // namespace velaryon::plan_window::widget_catalog
