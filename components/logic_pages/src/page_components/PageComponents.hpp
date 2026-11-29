#pragma once

#include <QComboBox>
#include <QLabel>
#include <QString>
#include <QWidget>

/**
 * @brief Création des widgets élémentaires des pages, aux largeurs de la
 * maquette (widget_builders.py, layout_constants.py).
 *
 * Le parent Qt fourni devient propriétaire du widget créé ; la référence
 * renvoyée ne fait qu'observer. Listes et boutons de ligne ont une largeur
 * minimale COMBO_WIDTH et s'élargissent (EXPANDING_STRETCH) avec la fenêtre ;
 * une liste demande la largeur de son texte le plus long.
 */
namespace velaryon::logic_pages::page_components::PageComponents {

/// Largeur standard des libellés.
inline constexpr int LABEL_WIDTH = 110;
/// Largeur minimale des listes déroulantes et boutons de ligne (ils s'élargissent avec la fenêtre).
inline constexpr int COMBO_WIDTH = 140;
/// Espacement entre les widgets d'une ligne (Row).
inline constexpr int ROW_SPACING = 12;
/// Part de la largeur libre donnée aux listes et boutons extensibles.
inline constexpr int EXPANDING_STRETCH = 1;

/**
 * @brief Crée un libellé.
 * @param text Texte affiché.
 * @param width Largeur fixe ; 0 = largeur naturelle.
 * @param parent Parent Qt propriétaire.
 */
QLabel& makeLabel(const QString& text, int width, QWidget& parent);

/// @brief Crée une liste déroulante extensible (largeur minimale COMBO_WIDTH). @param parent Parent Qt propriétaire.
QComboBox& makeCombo(QWidget& parent);

} // namespace velaryon::logic_pages::page_components::PageComponents
