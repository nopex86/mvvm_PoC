#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

#include <QObject>
#include <QPointF>
#include <QRectF>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/plan_window/plan/layout_store_interface/IPlanLayoutStore.hpp"
#include "velaryon/plan_window/plan/layout_store_interface/PlacedWidget.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistry.hpp"

namespace velaryon::plan_window::plan {

/**
 * @brief View-Model du plan : source de vérité de sa disposition.
 *
 * Contient les afficheurs posés (type, géométrie, ordre d'empilement), le
 * mode édition et le cadre affiché hors édition. Ne crée jamais de widget :
 * c'est le rôle de PlanView.
 * - addWidget() vérifie le typeId et prend la taille par défaut via
 *   IPlanWidgetFactoryRegistry::factory(typeId)->defaultSize(), centrée sur center.
 * - load() remplace toute la disposition puis émet layoutReset() ; la vue
 *   reconstruit alors ses items.
 */
class PlanViewModel : public QObject {
    Q_OBJECT
public:
    using PlacedWidget = layout_store_interface::PlacedWidget;
    using IPlanLayoutStore = layout_store_interface::IPlanLayoutStore;
    using IPlanWidgetFactoryRegistry = velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry;

    /**
     * @brief Construit le View-Model.
     * @param factoryRegistry Registre des fabriques (taille par défaut, validation du typeId).
     * @param layoutStore Support de sauvegarde ; peut être nul (load()/save() renvoient alors Err).
     * @param parent Parent Qt.
     */
    PlanViewModel(std::shared_ptr<IPlanWidgetFactoryRegistry> factoryRegistry,
                  std::shared_ptr<IPlanLayoutStore> layoutStore, QObject* parent = nullptr);
    ~PlanViewModel() override = default;

    /// @brief Afficheurs posés, de l'arrière-plan (index 0) vers le premier plan.
    const std::vector<PlacedWidget>& widgets() const;

    /// @brief Afficheur d'identifiant donné. @return Ok(afficheur) ou Err si inconnu.
    velaryon::core::Result<PlacedWidget, QString> widget(std::uint64_t id) const;

    /// @brief Cadre (coordonnées plan) à afficher hors mode édition.
    std::optional<QRectF> displayFrame() const;

    /// @brief Indique si le plan est en mode édition.
    bool isEditMode() const;

    /**
     * @brief Pose un nouvel afficheur au premier plan.
     * @param typeId Type d'afficheur (doit être enregistré).
     * @param center Centre de l'afficheur (coordonnées plan) ; la taille est
     *        IPlanWidgetFactory::defaultSize().
     * @return Ok(identifiant) ou Err(message) si le type est inconnu.
     */
    velaryon::core::Result<std::uint64_t, QString> addWidget(const QString& typeId, const QPointF& center);

    bool canBringToFront(std::uint64_t id) const;
    bool canSendToBack(std::uint64_t id) const;
    bool canBringForward(std::uint64_t id) const;
    bool canSendBackward(std::uint64_t id) const;

    /// @brief Remplace la disposition par celle du support. @return Ok(true) ou Err(message).
    velaryon::core::Result<bool, QString> load();

    /// @brief Sauvegarde la disposition dans le support. @return Ok(true) ou Err(message).
    velaryon::core::Result<bool, QString> save();

public slots:
    void removeWidget(std::uint64_t id);
    void setGeometry(std::uint64_t id, const QRectF& geometry);
    void bringToFront(std::uint64_t id);
    void sendToBack(std::uint64_t id);
    void bringForward(std::uint64_t id);
    void sendBackward(std::uint64_t id);
    void setEditMode(bool enabled);
    void setDisplayFrame(const QRectF& frame);

signals:
    void widgetAdded(std::uint64_t id);
    void widgetRemoved(std::uint64_t id);
    void geometryChanged(std::uint64_t id);
    void stackOrderChanged();
    void editModeChanged(bool enabled);
    void displayFrameChanged();
    /// Toute la disposition a été remplacée (load()) : la vue doit tout reconstruire.
    void layoutReset();

private:
    PlacedWidget* find(std::uint64_t id);

    /// Registre partagé.
    std::shared_ptr<IPlanWidgetFactoryRegistry> m_factoryRegistry;
    /// Support de sauvegarde partagé (nul tant qu'aucune implémentation n'existe).
    std::shared_ptr<IPlanLayoutStore> m_layoutStore;
    /// Afficheurs posés, possédés par valeur ; l'ordre est l'ordre d'empilement.
    std::vector<PlacedWidget> m_widgets;
    std::optional<QRectF> m_displayFrame;
    bool m_editMode = false;
    std::uint64_t m_nextId = 1;
};

} // namespace velaryon::plan_window::plan
