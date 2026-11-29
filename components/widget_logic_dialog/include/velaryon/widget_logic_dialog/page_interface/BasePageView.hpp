#pragma once

#include <QPointer>
#include <QVBoxLayout>
#include <QWidget>

#include "velaryon/view_model_provider_interface/IViewModelProvider.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"

namespace velaryon::widget_logic_dialog::page_interface {

/**
 * @brief Vue de base d'une page de la fenêtre de logique de widget.
 *
 * Fournit le gabarit graphique commun : un titre centré (issu du View-Model)
 * puis une zone de contenu défilante. Les pages concrètes y ajoutent leurs
 * lignes via addContentWidget(). Classe abstraite : son constructeur est
 * protégé, elle n'est instanciable qu'à travers une page dérivée.
 * Possession : le View-Model de page est observé (QPointer) ; la zone de
 * contenu (QVBoxLayout) et ses lignes sont des enfants Qt de la page.
 */
class BasePageView : public QWidget,
                     public velaryon::view_model_provider_interface::IViewModelProvider {
    Q_OBJECT
public:
    ~BasePageView() override = default;

    /**
     * @brief View-Model observé par la page.
     * @return Vue non propriétaire, nullptr si le View-Model a été détruit.
     */
    BasePageViewModel* viewModel() const override;

    /**
     * @brief Taille souhaitée : la largeur tient compte du contenu défilant
     * (QScrollArea ne la transmet pas), pour que la fenêtre s'ouvre assez large
     * pour lire les noms de canaux (au minimum la taille de la maquette).
     */
    QSize sizeHint() const override;

protected:
    /**
     * @brief Construit le gabarit de page.
     * @param viewModel View-Model emprunté ; sa durée de vie est gérée ailleurs.
     * @param parent Parent Qt propriétaire (convention QWidget).
     */
    explicit BasePageView(BasePageViewModel& viewModel, QWidget* parent = nullptr);

    /**
     * @brief Ajoute une ligne à la fin de la zone de contenu.
     * @param widget Widget dont la propriété Qt est transférée à la zone de contenu.
     */
    void addContentWidget(QWidget& widget);

    /**
     * @brief Retire et détruit (deleteLater) toutes les lignes de la zone de contenu.
     *
     * Destruction différée : utilisable depuis un signal émis par une ligne.
     */
    void clearContent();

private:
    QPointer<BasePageViewModel> m_viewModel;
    QPointer<QVBoxLayout> m_contentLayout;
};

} // namespace velaryon::widget_logic_dialog::page_interface
