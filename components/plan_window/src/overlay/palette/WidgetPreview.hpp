#pragma once

#include <QPixmap>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/plan_widget_interface/IPlanWidgetFactory.hpp"

/**
 * @brief Aperçu d'un afficheur pour la palette.
 */
namespace velaryon::plan_window::overlay::palette::WidgetPreview {

/**
 * @brief Capture la vue d'aperçu d'un afficheur.
 *
 * Crée la vue SANS View-Model (createPreviewView() : aucun effet de bord), la
 * capture (grab) à defaultSize(), puis la détruit (std::unique_ptr local). La
 * capture n'est réduite que si elle est plus large que targetWidth ; elle n'est
 * jamais agrandie. L'aperçu est une image, non cliquable, affichée « à vide ».
 *
 * @param factory Fabrique de l'afficheur.
 * @param targetWidth Largeur maximale de l'aperçu (pixels logiques).
 * @return Ok(image) ou Err(message) si la vue n'a pas pu être créée.
 */
velaryon::core::Result<QPixmap, QString> make(velaryon::plan_widget_interface::IPlanWidgetFactory& factory,
                                    int targetWidth);

} // namespace velaryon::plan_window::overlay::palette::WidgetPreview
