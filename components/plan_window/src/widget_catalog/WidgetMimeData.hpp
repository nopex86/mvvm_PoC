#pragma once

#include <memory>
#include <optional>

#include <QMimeData>
#include <QString>

/**
 * @brief Format du glisser-déposer palette -> plan.
 *
 * Seul le typeId de l'afficheur transite ; sa taille vient de
 * IPlanWidgetFactory::defaultSize().
 */
namespace velaryon::plan_window::widget_catalog::WidgetMimeData {

/// Type MIME des données glissées depuis la palette.
inline constexpr char MIME_TYPE[] = "application/x-afficheur-widget";

/**
 * @brief Encode le typeId d'un afficheur pour un QDrag.
 * @param typeId Type de l'afficheur glissé.
 * @return Données possédées par l'appelant, cédées au QDrag de PaletteItem
 *         (setMimeData).
 */
std::unique_ptr<QMimeData> encode(const QString& typeId);

/**
 * @brief Indique si des données de glisser-déposer viennent de la palette.
 * @param mimeData Données reçues.
 */
bool canDecode(const QMimeData& mimeData);

/**
 * @brief Décode le typeId d'un afficheur glissé.
 *
 * Simple vérification (pas une erreur) : des données venant d'ailleurs que
 * la palette sont ignorées.
 *
 * @param mimeData Données reçues.
 * @return Le typeId, ou std::nullopt si le format est absent ou vide.
 */
std::optional<QString> decode(const QMimeData& mimeData);

} // namespace velaryon::plan_window::widget_catalog::WidgetMimeData
