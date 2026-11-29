#pragma once

#include <QFrame>
#include <QLabel>
#include <QPointer>
#include <QPushButton>
#include <QWidget>

#include "velaryon/valve_control_widget/ValveControlWidgetPresentation.hpp"
#include "velaryon/valve_control_widget/ValveControlWidgetViewModel.hpp"
#include "velaryon/view_model_provider_interface/IViewModelProvider.hpp"

namespace velaryon::valve_control_widget {

/**
 * @brief Widget de contrôle de vanne (rendu de la maquette).
 *
 * Rendu de la maquette (valve_display_widget.py, style valve_style.py), sauf le
 * double cadre : une seule bordure épaisse (6 px, à la place de l'espace entre
 * les deux cadres bleus, qui disparaissent), puis titre, séparateur, ligne
 * position + ΔP, bouton de commande centré.
 * La couleur de la position colore à la fois son texte et la bordure épaisse.
 * Commandes bloquées : tout le widget est grisé et le bouton désactivé.
 * Clic sur le bouton : viewModel.requestCommand(). Retour visuel du bouton :
 * survol (fond bleu clair), appui (fond plein), curseur main si la commande est
 * possible, curseur interdit sinon.
 *
 * Possession : le View-Model appartient à la vue (parent Qt, donné par
 * PlanWidgetFactory::createWidget()) et n'est qu'observé ici (QPointer) ; les
 * libellés, cadres et bouton sont des enfants Qt de la vue.
 */
class ValveControlWidget : public QWidget, public velaryon::view_model_provider_interface::IViewModelProvider {
    Q_OBJECT
public:
    /**
     * @brief Vue d'aperçu (palette), sans View-Model : textes de la maquette
     *        (« SV22 », « Open », « ΔP : 0 bar », « Close »).
     * @param parent Parent Qt.
     */
    explicit ValveControlWidget(QWidget* parent = nullptr);

    /**
     * @brief Vue de l'afficheur posé sur le plan.
     * @param viewModel View-Model observé (non possédé).
     * @param parent Parent Qt.
     */
    ValveControlWidget(ValveControlWidgetViewModel& viewModel, QWidget* parent = nullptr);
    ~ValveControlWidget() override = default;

    /// @brief View-Model observé (nullptr pour un aperçu ou s'il a été détruit).
    ValveControlWidgetViewModel* viewModel() const override;

private:
    void buildLayout();
    void applyPresentation(const ValveControlWidgetPresentation& presentation);
    /// Applique la présentation courante du View-Model (signal presentationChanged).
    void onPresentationChanged();

    QPointer<ValveControlWidgetViewModel> m_viewModel;
    QPointer<QFrame> m_outerFrame;
    QPointer<QLabel> m_titleLabel;
    QPointer<QLabel> m_stateLabel;
    QPointer<QLabel> m_pressureDeltaLabel;
    QPointer<QPushButton> m_commandButton;
};

} // namespace velaryon::valve_control_widget
