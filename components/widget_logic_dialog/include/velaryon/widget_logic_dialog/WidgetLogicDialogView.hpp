#pragma once

#include <memory>
#include <vector>

#include <QDialog>
#include <QPointer>
#include <QWidget>

#include "velaryon/view_model_provider_interface/IViewModelProvider.hpp"
#include "velaryon/widget_logic_dialog/WidgetLogicDialogViewModel.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewFactory.hpp"

class QListWidget;
class QStackedWidget;

namespace velaryon::widget_logic_dialog {

/**
 * @brief Fenêtre (popup) d'édition de la logique d'un widget.
 *
 * Affiche à gauche la liste des pages et à droite la page sélectionnée ; en
 * bas à droite, les boutons Annuler / Appliquer / OK. Les vues de page sont
 * construites par les fabriques fournies, en fonction des View-Models de page
 * exposés par le WidgetLogicDialogViewModel (première fabrique pertinente).
 * Les fabriques ne servent que dans le constructeur : la vue n'en garde aucune.
 * Une page sans vue, ou dont la construction a échoué, affiche son message.
 * Boutons :
 * - Annuler : reject() ;
 * - Appliquer : applyAll() ;
 * - OK : applyAll(), puis accept() si tout a réussi.
 */
class WidgetLogicDialogView : public QDialog,
                              public velaryon::view_model_provider_interface::IViewModelProvider {
    Q_OBJECT
public:
    using IPageViewFactory = page_interface::IPageViewFactory;
    using PageViewFactoryList = std::vector<std::shared_ptr<IPageViewFactory>>;

    /**
     * @brief Construit la fenêtre et ses pages.
     * @param widgetLogicDialogViewModel View-Model observé (non possédé).
     * @param pageViewFactoryList Fabriques de vues de page candidates ; la
     *        première fabrique pertinente pour un View-Model de page est utilisée.
     * @param parent Parent Qt (convention QWidget).
     */
    WidgetLogicDialogView(WidgetLogicDialogViewModel& widgetLogicDialogViewModel,
                          const PageViewFactoryList& pageViewFactoryList,
                          QWidget* parent = nullptr);
    ~WidgetLogicDialogView() override = default;

    /**
     * @brief View-Model observé par la fenêtre.
     * @return Vue non propriétaire, nullptr si le View-Model a été détruit.
     */
    WidgetLogicDialogViewModel* viewModel() const override;

private:
    void buildPages(const PageViewFactoryList& pageViewFactoryList);
    void addPage(const QString& title, QWidget& page);
    void addErrorPage(const QString& title, const QString& message);
    bool applyChanges();

    /// Observé (QPointer) ; la fenêtre en est aussi le parent Qt quand elle est
    /// ouverte par PlanWindow (setParent après construction).
    QPointer<WidgetLogicDialogViewModel> m_widgetLogicDialogViewModel;
    /// Enfant Qt de la fenêtre.
    QPointer<QListWidget> m_pageList;
    /// Enfant Qt de la fenêtre ; possède les vues de page.
    QPointer<QStackedWidget> m_pageStack;
};

} // namespace velaryon::widget_logic_dialog
