#pragma once

#include <QPointer>
#include <QString>
#include <QWidget>

#include "velaryon/core/result.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageView.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"

namespace velaryon::widget_logic_dialog::page_interface {

/**
 * @brief Fabrique de vues de page pour la fenêtre de logique de widget.
 *
 * Chaque fabrique sait reconnaître les View-Models de page qu'elle peut
 * afficher et construire la vue correspondante.
 */
class IPageViewFactory {
public:
    virtual ~IPageViewFactory() = default;

    /**
     * @brief Indique si cette fabrique sait afficher le View-Model donné.
     * @param page View-Model de page à afficher.
     */
    virtual bool isRelevantFor(const BasePageViewModel& page) const = 0;

    /**
     * @brief Construit la vue de la page.
     * @param page View-Model emprunté, observé par la vue créée.
     * @param parent Parent Qt qui devient propriétaire de la vue créée.
     * @return Ok(vue observée) ou Err(message) si la construction échoue.
     */
    virtual velaryon::core::Result<QPointer<BasePageView>, QString>
    createView(BasePageViewModel& page, QWidget* parent) const = 0;

protected:
    IPageViewFactory() = default;
    IPageViewFactory(const IPageViewFactory&) = default;
    IPageViewFactory& operator=(const IPageViewFactory&) = default;
};

} // namespace velaryon::widget_logic_dialog::page_interface
