#pragma once

#include <memory>
#include <optional>

#include <QGraphicsObject>
#include <QGraphicsProxyWidget>
#include <QPointer>
#include <QRectF>
#include <QSizeF>
#include <QWidget>

#include "velaryon/plan_window/plan/editable_item/ResizeInteraction.hpp"
#include "velaryon/view_model_provider_interface/IViewModelProvider.hpp"

namespace velaryon::plan_window::plan::editable_item {

/**
 * @brief Item générique du plan embarquant n'importe quel QWidget.
 *
 * Classe concrète et générique : embarque n'importe quel QWidget (via un
 * QGraphicsProxyWidget) et porte toute la logique d'édition (déplacement,
 * poignées, cadre de sélection) ; les afficheurs n'en dérivent pas.
 * - En édition : l'item capte la souris, le widget embarqué n'est pas touchable.
 * - Hors édition : la souris et le survol passent au widget embarqué (l'item
 *   n'accepte le survol qu'en édition, sinon le :hover du widget ne marche pas).
 *
 * viewModel() relaie le IViewModelProvider du widget embarqué : la fenêtre de
 * logique reçoit ainsi le View-Model sans connaître le widget concret.
 * Il ne connaît ni son identifiant ni le PlanViewModel : la fin d'un
 * déplacement ou d'un redimensionnement (relâchement de la souris) est
 * signalée une seule fois par geometryEdited() ; PlanView la relaie au
 * View-Model. Taille minimale : minimumSizeHint() du contenu, bornée par MIN_SIZE.
 *
 * Possession : le proxy est un item enfant de l'item ; il possède le widget
 * embarqué (setWidget(content.release())), qui possède lui-même son View-Model
 * (parent Qt).
 */
class EditableWidgetItem : public QGraphicsObject,
                           public velaryon::view_model_provider_interface::IViewModelProvider {
    Q_OBJECT
public:
    /// Taille des poignées à l'écran, indépendante du zoom.
    static constexpr double HANDLE_PX = 9.0;
    /// Taille minimale absolue d'un item.
    static constexpr QSizeF MIN_SIZE{40.0, 30.0};

    /**
     * @brief Construit l'item.
     * @param content Widget embarqué ; sa propriété est cédée au proxy de l'item.
     * @param geometry Position et taille initiales (coordonnées scène).
     * @param parent Item parent éventuel (convention QGraphicsItem).
     */
    EditableWidgetItem(std::unique_ptr<QWidget> content, const QRectF& geometry,
                       QGraphicsItem* parent = nullptr);
    ~EditableWidgetItem() override = default;

    /// @brief Position et taille de l'item en coordonnées scène.
    QRectF sceneGeometry() const;

    /// @brief Place et dimensionne l'item (coordonnées scène).
    void setSceneGeometry(const QRectF& geometry);

    /// @brief Active ou désactive le mode édition de l'item.
    void setEditMode(bool enabled);

    /// @brief Indique si l'item est en mode édition.
    bool isEditMode() const;

    /**
     * @brief View-Model du widget embarqué.
     * @return Celui exposé par le widget s'il implémente IViewModelProvider,
     *         nullptr sinon. Vue non propriétaire.
     */
    QObject* viewModel() const override;

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget = nullptr) override;

signals:
    /// Émis une fois à la fin d'un déplacement ou d'un redimensionnement.
    void geometryEdited(const QRectF& geometry);

protected:
    void hoverMoveEvent(QGraphicsSceneHoverEvent* event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

private:
    double viewScale() const;
    double handleSize() const;
    void applyInteractionMode();

    QRectF m_rect;
    QSizeF m_minimumSize;
    bool m_editMode = false;
    /// Item enfant (parent QGraphicsItem), propriétaire du widget embarqué.
    QPointer<QGraphicsProxyWidget> m_proxy;
    /// Possédé par valeur.
    ResizeInteraction m_resizeInteraction;
    std::optional<QPointF> m_moveStartPos;
};

} // namespace velaryon::plan_window::plan::editable_item
