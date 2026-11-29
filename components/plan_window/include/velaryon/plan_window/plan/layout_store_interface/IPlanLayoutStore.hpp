#pragma once

#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/plan_window/plan/layout_store_interface/PlanLayout.hpp"

namespace velaryon::plan_window::plan::layout_store_interface {

/**
 * @brief Support de sauvegarde de la disposition d'un plan (fichier JSON...).
 *
 * Entrée pour écrire un support de sauvegarde ; pas d'implémentation pour
 * l'instant (le PlanViewModel reçoit un support nul).
 */
class IPlanLayoutStore {
public:
    virtual ~IPlanLayoutStore() = default;

    /// @brief Lit la disposition sauvegardée. @return Ok(disposition) ou Err(message).
    virtual velaryon::core::Result<PlanLayout, QString> load() = 0;

    /// @brief Sauvegarde une disposition. @return Ok(true) ou Err(message).
    virtual velaryon::core::Result<bool, QString> save(const PlanLayout& layout) = 0;

protected:
    IPlanLayoutStore() = default;
    IPlanLayoutStore(const IPlanLayoutStore&) = default;
    IPlanLayoutStore& operator=(const IPlanLayoutStore&) = default;
};

} // namespace velaryon::plan_window::plan::layout_store_interface
