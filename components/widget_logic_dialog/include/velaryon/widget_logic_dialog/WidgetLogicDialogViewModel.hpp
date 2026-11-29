#pragma once

#include <memory>
#include <vector>

#include <QList>
#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/logic_widget_interface/ILogicWidget.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewModelFactory.hpp"

namespace velaryon::widget_logic_dialog {

/**
 * @brief View-Model de la fenêtre d'édition de la logique d'un widget.
 *
 * Reçoit le View-Model du widget dont la logique est à éditer ainsi que les
 * fabriques capables de construire les View-Models de page adaptés. Seules
 * les fabriques pertinentes pour ce widget (isRelevantFor()) produisent une page.
 *
 * Le View-Model du widget est seulement observé (QPointer) : fermer la fenêtre
 * ne détruit pas l'afficheur, et supprimer l'afficheur ne fait pas planter la
 * fenêtre. La conversion QObject -> ILogicWidget est refaite à chaque appel.
 */
class WidgetLogicDialogViewModel : public QObject {
    Q_OBJECT
public:
    using BasePageViewModel = page_interface::BasePageViewModel;
    using IPageViewModelFactory = page_interface::IPageViewModelFactory;
    using ILogicWidget = velaryon::logic_widget_interface::ILogicWidget;
    using PageViewModelFactoryList = std::vector<std::shared_ptr<IPageViewModelFactory>>;

    /**
     * @brief Indique si un objet a une logique éditable par cette fenêtre.
     *
     * Vérification de condition (pas une erreur) : permet par exemple de
     * griser l'entrée « Paramétrer la logique » d'un afficheur sans logique.
     *
     * @param object View-Model d'un afficheur.
     * @return true si l'objet implémente ILogicWidget.
     */
    static bool isEditable(const QObject& object);

    /**
     * @brief Construit le View-Model de la fenêtre.
     * @param logicWidget View-Model du widget édité, observé (non possédé). Il
     *        doit implémenter ILogicWidget ; sinon pageViewModels() renvoie Err.
     * @param pageFactoryList Fabriques de View-Models de page candidates.
     * @param parent Parent Qt propriétaire (convention QObject).
     */
    WidgetLogicDialogViewModel(QObject& logicWidget,
                               PageViewModelFactoryList pageFactoryList,
                               QObject* parent = nullptr);
    ~WidgetLogicDialogViewModel() override = default;

    /**
     * @brief View-Models des pages pertinentes pour le widget édité.
     *
     * Les pages sont construites au premier appel puis mises en cache ; elles
     * sont possédées par ce View-Model (parent Qt).
     *
     * @return Ok(liste de vues non propriétaires, dans l'ordre des fabriques)
     *         ou Err(message) si le widget édité a été détruit, s'il
     *         n'implémente pas ILogicWidget ou si une fabrique échoue.
     */
    velaryon::core::Result<QList<BasePageViewModel*>, QString> pageViewModels();

    /**
     * @brief Applique successivement le contenu de chaque page.
     * @return Ok(true) si toutes les pages ont été appliquées, Err(message)
     *         dès la première page en échec (les suivantes ne sont pas appliquées).
     */
    velaryon::core::Result<bool, QString> applyAll();

private:
    QPointer<QObject> m_logicWidget;
    PageViewModelFactoryList m_pageFactoryList;
    QList<QPointer<BasePageViewModel>> m_pageViewModels;
    bool m_pagesBuilt = false;
};

} // namespace velaryon::widget_logic_dialog
