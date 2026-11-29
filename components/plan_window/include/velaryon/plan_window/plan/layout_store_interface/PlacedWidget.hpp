#pragma once

#include <cstdint>

#include <QRectF>
#include <QString>

namespace velaryon::plan_window::plan::layout_store_interface {

/**
 * @brief Un afficheur posé sur le plan.
 *
 * L'ordre d'empilement est l'ordre dans la liste qui le contient
 * (index 0 = arrière-plan).
 */
struct PlacedWidget {
    std::uint64_t id = 0;  ///< Identifiant unique dans le plan.
    QString typeId;        ///< Type d'afficheur (IPlanWidgetFactory::typeId()).
    QRectF geometry;       ///< Position et taille en coordonnées plan (scène).
};

} // namespace velaryon::plan_window::plan::layout_store_interface
