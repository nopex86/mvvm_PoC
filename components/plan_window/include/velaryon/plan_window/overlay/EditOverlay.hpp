#pragma once

#include <QObject>
#include <QPointer>
#include <QPushButton>

#include "velaryon/plan_window/overlay/palette/WidgetPalette.hpp"
#include "velaryon/plan_window/plan/PlanView.hpp"
#include "velaryon/plan_window/plan/PlanViewModel.hpp"
#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistry.hpp"

namespace velaryon::plan_window::overlay {

/**
 * @brief Overlay posé par-dessus le plan : boutons « Edit » / « < » et palette.
 *
 * Boutons « Edit » / « Stop Edit » et « < » / « > », plus la palette, posés
 * par-dessus le viewport du plan : le plan n'est jamais redimensionné par
 * l'ouverture de la palette.
 *
 * Couplage fort assumé avec le plan (l'overlay n'existe pas sans plan), mais
 * aucun accès aux items ni aux afficheurs ; il n'utilise que :
 * - PlanViewModel : setEditMode() / isEditMode(), editModeChanged() ;
 * - PlanView : layoutChanged() et la géométrie du viewport.
 * Palette visible = ouverte ET mode édition.
 *
 * Possession : tout ce que crée l'overlay (boutons, palette), et l'overlay
 * lui-même, a le plan pour parent Qt : détruire le plan détruit l'overlay et ses
 * widgets. L'overlay ne fait qu'observer (QPointer) le plan, son View-Model et
 * ses widgets.
 */
class EditOverlay : public QObject {
    Q_OBJECT
public:
    static constexpr int MARGIN = 10;

    /**
     * @brief Construit l'overlay (parent Qt : le plan).
     * @param view Plan sur lequel l'overlay est posé.
     * @param planViewModel View-Model du plan (mode édition).
     * @param factoryRegistry Registre emprunté pour construire la palette.
     */
    EditOverlay(plan::PlanView& view, plan::PlanViewModel& planViewModel,
                const velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry& factoryRegistry);
    ~EditOverlay() override = default;

    /**
     * @brief Ouvre ou ferme la palette.
     *
     * L'état est conservé hors mode édition : la palette y est seulement
     * cachée, et réapparaît au retour en édition si elle était ouverte.
     */
    void setPaletteOpen(bool opened);

public slots:
    void togglePalette();
    /// Replace boutons et palette selon la zone visible du plan.
    void relayout();

private:
    void onEditModeChanged(bool enabled);
    /// Palette ouverte ET mode édition actif.
    bool isPaletteShown() const;

    QPointer<plan::PlanView> m_view;
    QPointer<plan::PlanViewModel> m_planViewModel;
    QPointer<QPushButton> m_editButton;
    QPointer<QPushButton> m_panelButton;
    QPointer<palette::WidgetPalette> m_palette;
    bool m_paletteOpen = false;
};

} // namespace velaryon::plan_window::overlay
