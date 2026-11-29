#pragma once

#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/logic_widget_interface/ILogicWidget.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"

namespace velaryon::widget_logic_dialog::page_interface {

/**
 * @brief Fabrique de View-Models de page pour la fenêtre de logique de widget.
 *
 * Chaque fabrique sait reconnaître les widgets pour lesquels sa page a un
 * sens (en vérifiant les capacités qu'ils implémentent) et construire le
 * View-Model correspondant.
 */
class IPageViewModelFactory {
public:
    using ILogicWidget = velaryon::logic_widget_interface::ILogicWidget;

    virtual ~IPageViewModelFactory() = default;

    /**
     * @brief Indique si la page produite s'applique au widget donné.
     *
     * Simple vérification de condition (pas une erreur) : renvoie false si le
     * widget n'offre pas les capacités nécessaires à la page.
     *
     * @param logicWidget Logique du widget éditée.
     */
    virtual bool isRelevantFor(const ILogicWidget& logicWidget) const = 0;

    /**
     * @brief Construit le View-Model de la page.
     * @param logicWidget Logique du widget éditée (empruntée).
     * @param parent Parent Qt qui devient propriétaire du View-Model créé.
     * @return Ok(View-Model observé) ou Err(message) si la construction échoue.
     */
    virtual velaryon::core::Result<QPointer<BasePageViewModel>, QString>
    createViewModel(ILogicWidget& logicWidget, QObject* parent) const = 0;

protected:
    IPageViewModelFactory() = default;
    IPageViewModelFactory(const IPageViewModelFactory&) = default;
    IPageViewModelFactory& operator=(const IPageViewModelFactory&) = default;
};

} // namespace velaryon::widget_logic_dialog::page_interface
