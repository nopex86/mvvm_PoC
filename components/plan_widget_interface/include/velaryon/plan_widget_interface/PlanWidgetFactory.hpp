#pragma once

#include <memory>
#include <type_traits>
#include <utility>

#include <QObject>
#include <QString>
#include <QWidget>

#include "velaryon/core/result.hpp"
#include "velaryon/plan_widget_interface/IPlanWidgetFactory.hpp"
#include "velaryon/view_model_provider_interface/IViewModelProvider.hpp"

namespace velaryon::plan_widget_interface {

/**
 * @brief Aide facultative pour écrire la fabrique d'un afficheur.
 *
 * L'afficheur n'implémente que typeId(), displayName(), defaultSize() et
 * createViewModel() ; les dépendances du View-Model sont passées au
 * constructeur de la fabrique dérivée.
 *
 * Vérifié à la compilation :
 * - TView dérive de QWidget et de IViewModelProvider ;
 * - TViewModel dérive de QObject ;
 * - TView se construit avec (QWidget* parent) pour l'aperçu, sans View-Model ;
 * - TView se construit avec (TViewModel&, QWidget* parent) pour l'afficheur.
 *
 * Le contenu du constructeur sans View-Model n'est pas vérifié : il ne doit
 * pas créer de View-Model lui-même.
 *
 * @tparam TView Vue de l'afficheur.
 * @tparam TViewModel View-Model de l'afficheur.
 */
template <typename TView, typename TViewModel>
class PlanWidgetFactory : public IPlanWidgetFactory {
    static_assert(std::is_base_of_v<QWidget, TView>, "TView doit dériver de QWidget.");
    static_assert(std::is_base_of_v<velaryon::view_model_provider_interface::IViewModelProvider, TView>,
                  "TView doit implémenter IViewModelProvider.");
    static_assert(std::is_base_of_v<QObject, TViewModel>, "TViewModel doit dériver de QObject.");
    static_assert(std::is_constructible_v<TView, QWidget*>,
                  "TView doit avoir un constructeur (QWidget* parent) sans View-Model (aperçu).");
    static_assert(std::is_constructible_v<TView, TViewModel&, QWidget*>,
                  "TView doit avoir un constructeur (TViewModel&, QWidget* parent).");

public:
    using WidgetResult = velaryon::core::Result<std::unique_ptr<QWidget>, QString>;

    WidgetResult createPreviewView() override
    {
        std::unique_ptr<QWidget> view = std::make_unique<TView>(static_cast<QWidget*>(nullptr));
        return WidgetResult(velaryon::core::ok_tag, std::move(view));
    }

    WidgetResult createWidget() override
    {
        velaryon::core::Result<std::unique_ptr<TViewModel>, QString> created{createViewModel()};
        if (created.is_err()) {
            return WidgetResult(velaryon::core::err_tag, created.unwrap_err());
        }
        std::unique_ptr<TViewModel> viewModel = std::move(created).unwrap();
        if (!viewModel) {
            return WidgetResult(velaryon::core::err_tag,
                                QObject::tr("La fabrique a renvoyé un View-Model nul."));
        }
        auto view = std::make_unique<TView>(*viewModel, static_cast<QWidget*>(nullptr));
        // La vue devient propriétaire du View-Model (parent Qt) : le
        // std::unique_ptr renonce à sa propriété pour éviter une double libération.
        viewModel->setParent(view.get());
        static_cast<void>(viewModel.release());
        return WidgetResult(velaryon::core::ok_tag, std::unique_ptr<QWidget>(std::move(view)));
    }

protected:
    /**
     * @brief Crée le View-Model de l'afficheur avec ses dépendances.
     * @return Ok(View-Model) ou Err(message).
     */
    virtual velaryon::core::Result<std::unique_ptr<TViewModel>, QString> createViewModel() = 0;
};

} // namespace velaryon::plan_widget_interface
