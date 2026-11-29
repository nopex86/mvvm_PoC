#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <unordered_map>

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPointer>
#include <QRectF>
#include <QString>

#include "velaryon/plan_window/plan/PlanViewModel.hpp"
#include "velaryon/plan_window/plan/editable_item/EditableWidgetItem.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistry.hpp"
#include "velaryon/view_model_provider_interface/IViewModelProvider.hpp"

namespace velaryon::plan_window::plan {

/**
 * @brief Plan mobile / zoomable affichant la disposition d'un PlanViewModel.
 *
 * Ne connaît que EditableWidgetItem et le registre de fabriques, jamais un
 * afficheur concret.
 * - En mode édition : déplacement du plan (glisser sur le fond), zoom
 *   (molette), double-clic / menu contextuel sur un afficheur.
 * - Hors édition : navigation verrouillée ; le cadre affiché (displayFrame)
 *   est ré-ajusté à chaque redimensionnement.
 * - Les afficheurs peuvent être déposés depuis la palette dans les deux modes.
 *
 * Synchronisation avec le PlanViewModel :
 * - widgetAdded / layoutReset : factory(typeId)->createWidget(), puis un
 *   EditableWidgetItem posé à PlacedWidget::geometry ;
 * - fin de déplacement ou de redimensionnement d'un item (geometryEdited) :
 *   viewModel.setGeometry() ;
 * - stackOrderChanged : z-value = index dans widgets() ;
 * - dépôt : WidgetMimeData::decode() puis viewModel.addWidget() ;
 * - sortie du mode édition : viewModel.setDisplayFrame(visibleSceneRect()) ;
 *   hors édition, fitFrame() suit displayFrame() à chaque redimensionnement.
 * Double-clic ou « Paramétrer » (mode édition) : configureRequested(item),
 * traité par PlanWindow, uniquement si le View-Model de l'item implémente
 * ILogicWidget (isConfigurable()). Sinon le double-clic ne fait rien (aucune
 * erreur) et l'entrée du menu est grisée.
 */
class PlanView : public QGraphicsView, public velaryon::view_model_provider_interface::IViewModelProvider {
    Q_OBJECT
public:
    using EditableWidgetItem = editable_item::EditableWidgetItem;
    using IPlanWidgetFactoryRegistry = velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry;

    static constexpr double ZOOM_STEP = 1.15;
    static constexpr double ZOOM_MIN = 0.2;
    static constexpr double ZOOM_MAX = 5.0;

    /**
     * @brief Construit le plan.
     * @param viewModel View-Model observé (non possédé).
     * @param factoryRegistry Registre utilisé pour créer les afficheurs.
     * @param parent Parent Qt.
     */
    PlanView(PlanViewModel& viewModel, std::shared_ptr<IPlanWidgetFactoryRegistry> factoryRegistry,
             QWidget* parent = nullptr);
    ~PlanView() override = default;

    /// @brief View-Model observé (nullptr s'il a été détruit).
    PlanViewModel* viewModel() const override;

    /// @brief Zone du plan (coordonnées scène) actuellement visible.
    QRectF visibleSceneRect() const;

signals:
    /// La zone visible a changé (taille, affichage) : l'overlay se replace.
    void layoutChanged();
    /// Un afficheur paramétrable demande l'ouverture de sa fenêtre de logique.
    void configureRequested(QPointer<velaryon::plan_window::plan::editable_item::EditableWidgetItem> item);
    /// Une action de l'utilisateur a échoué (ex. création d'un afficheur).
    void errorOccurred(const QString& message);

protected:
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;

private:
    void onWidgetAdded(std::uint64_t id);
    void onWidgetRemoved(std::uint64_t id);
    void onGeometryChanged(std::uint64_t id);
    void onStackOrderChanged();
    void onEditModeChanged(bool enabled);
    void onLayoutReset();
    std::optional<std::uint64_t> idAt(const QPoint& pos) const;
    bool isConfigurable(const EditableWidgetItem& item) const;
    void fitFrame();

    /// Observé (QPointer), possédé par la racine de composition.
    QPointer<PlanViewModel> m_viewModel;
    /// Registre partagé.
    std::shared_ptr<IPlanWidgetFactoryRegistry> m_factoryRegistry;
    /// Scène : enfant Qt du plan.
    QPointer<QGraphicsScene> m_scene;
    /// Un item par PlacedWidget, possédé par la scène ; retiré (removeItem puis
    /// deleteLater) sur widgetRemoved / layoutReset.
    std::unordered_map<std::uint64_t, QPointer<EditableWidgetItem>> m_items;
    bool m_centered = false;
};

} // namespace velaryon::plan_window::plan
