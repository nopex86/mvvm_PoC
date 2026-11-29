#pragma once

#include <array>
#include <optional>

#include <QPointF>
#include <QRectF>
#include <QSizeF>
#include <Qt>

#include "velaryon/plan_window/plan/editable_item/ResizeHandle.hpp"

namespace velaryon::plan_window::plan::editable_item {

/**
 * @brief Géométrie et suivi d'un redimensionnement par poignées.
 *
 * Géométrie pure des poignées, sans aucun QGraphicsItem : uniquement des
 * rectangles et des points. Ce code est ainsi testable unitairement et sorti
 * de EditableWidgetItem.
 */
class ResizeInteraction {
public:
    /**
     * @brief Rectangles des 8 poignées, indexés par ResizeHandle.
     * @param rect Rectangle de l'item (coordonnées locales).
     * @param handleSize Taille souhaitée d'une poignée (bornée au tiers du rectangle).
     */
    std::array<QRectF, RESIZE_HANDLE_COUNT> handleRects(const QRectF& rect, double handleSize) const;

    /**
     * @brief Poignée située sous un point.
     * @return La poignée touchée, ou std::nullopt.
     */
    std::optional<ResizeHandle> handleAt(const QRectF& rect, double handleSize,
                                         const QPointF& pos) const;

    /**
     * @brief Démarre un redimensionnement.
     * @param handle Poignée saisie.
     * @param scenePos Position de la souris (scène) au moment de la saisie.
     * @param sceneRect Rectangle de l'item (scène) au moment de la saisie.
     */
    void begin(ResizeHandle handle, const QPointF& scenePos, const QRectF& sceneRect);

    /**
     * @brief Calcule le nouveau rectangle (scène) pour une position de souris.
     * @param scenePos Position courante de la souris (scène).
     * @param minimumSize Taille minimale à respecter.
     * @return Rectangle (scène) ; celui de départ si aucun redimensionnement n'est actif.
     */
    QRectF update(const QPointF& scenePos, const QSizeF& minimumSize) const;

    /// @brief Termine le redimensionnement en cours.
    void end();

    /// @brief Indique si un redimensionnement est en cours.
    bool isActive() const;

    /// @brief Curseur à afficher au survol d'une poignée (ou de l'item si aucune).
    static Qt::CursorShape cursorFor(std::optional<ResizeHandle> handle);

private:
    std::optional<ResizeHandle> m_activeHandle;
    QPointF m_pressScenePos;
    QRectF m_pressRect;
};

} // namespace velaryon::plan_window::plan::editable_item
