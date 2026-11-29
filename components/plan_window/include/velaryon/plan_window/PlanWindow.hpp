#pragma once

#include <memory>
#include <vector>

#include <QPointer>
#include <QString>
#include <QWidget>

#include "velaryon/plan_window/overlay/EditOverlay.hpp"
#include "velaryon/plan_window/plan/PlanView.hpp"
#include "velaryon/plan_window/plan/PlanViewModel.hpp"
#include "velaryon/plan_window/plan/editable_item/EditableWidgetItem.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistry.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewFactory.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewModelFactory.hpp"

namespace velaryon::plan_window {

/**
 * @brief Plan d'afficheurs éditable, avec son overlay et la fenêtre de logique.
 *
 * Simple QWidget (pas la fenêtre principale de l'application) : il peut être
 * embarqué dans un onglet, un dock... et instancié plusieurs fois dans une
 * même application. Ni le plan, ni l'overlay, ni la fenêtre de logique ne
 * connaissent l'afficheur concret.
 *
 * Les afficheurs sont enregistrés dans le registre par leurs façades
 * d'assemblage, appelées par la racine de composition, qui passe le registre
 * ici sous IPlanWidgetFactoryRegistry. Le PlanViewModel est créé par la racine
 * de composition (qui lui injecte son IPlanLayoutStore) et emprunté ici.
 *
 * Possession : le plan (PlanView) est un enfant Qt de la fenêtre (layout) ;
 * l'overlay est un enfant Qt du plan. Le registre reçu est transmis au plan
 * sans être conservé ici.
 */
class PlanWindow : public QWidget {
    Q_OBJECT
public:
    using IPlanWidgetFactoryRegistry = velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry;
    using PageViewModelFactoryList =
        std::vector<std::shared_ptr<velaryon::widget_logic_dialog::page_interface::IPageViewModelFactory>>;
    using PageViewFactoryList =
        std::vector<std::shared_ptr<velaryon::widget_logic_dialog::page_interface::IPageViewFactory>>;

    /**
     * @brief Construit la fenêtre du plan.
     * @param planViewModel View-Model du plan, créé par la racine de
     *        composition et emprunté ici (il doit survivre à la fenêtre).
     * @param factoryRegistry Registre des fabriques d'afficheurs.
     * @param pageViewModelFactories Fabriques des View-Models de page de la fenêtre de logique.
     * @param pageViewFactories Fabriques des vues de page de la fenêtre de logique.
     * @param parent Parent Qt.
     */
    PlanWindow(plan::PlanViewModel& planViewModel,
               std::shared_ptr<IPlanWidgetFactoryRegistry> factoryRegistry,
               PageViewModelFactoryList pageViewModelFactories,
               PageViewFactoryList pageViewFactories, QWidget* parent = nullptr);
    ~PlanWindow() override = default;

    /// @brief Plan affiché.
    plan::PlanView& planView();

private:
    /**
     * @brief Ouvre la fenêtre de logique d'un afficheur.
     *
     * Appelée seulement pour un afficheur paramétrable (filtré par PlanView) :
     * item->viewModel() (IViewModelProvider) donne le View-Model de l'afficheur,
     * à partir duquel sont créés WidgetLogicDialogViewModel puis
     * WidgetLogicDialogView, ouverte en non modal (WA_DeleteOnClose). La vue du
     * dialog devient propriétaire de son View-Model (parent Qt, setParent après
     * construction).
     */
    void openLogicDialog(QPointer<plan::editable_item::EditableWidgetItem> item);
    void showError(const QString& message);

    QPointer<plan::PlanView> m_planView;
    QPointer<overlay::EditOverlay> m_overlay;
    PageViewModelFactoryList m_pageViewModelFactories;
    PageViewFactoryList m_pageViewFactories;
};

} // namespace velaryon::plan_window
