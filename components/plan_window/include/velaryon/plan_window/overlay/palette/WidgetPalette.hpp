#pragma once

#include <QFrame>

#include "velaryon/plan_widget_registry_interface/IPlanWidgetFactoryRegistry.hpp"

namespace velaryon::plan_window::overlay::palette {

/**
 * @brief Panneau latéral listant les afficheurs à glisser sur le plan.
 *
 * Une entrée par fabrique du registre, dans l'ordre d'enregistrement : aucune
 * liste codée en dur ni d'afficheur concret. La zone défilante (QScrollArea) et
 * les entrées sont des enfants Qt de la palette. Les
 * événements souris / drop sont absorbés pour ne pas traverser vers le plan
 * situé dessous.
 */
class WidgetPalette : public QFrame {
    Q_OBJECT
public:
    static constexpr int PANEL_WIDTH = 230;
    static constexpr int PREVIEW_WIDTH = 190;

    /**
     * @brief Construit la palette.
     * @param factoryRegistry Registre emprunté pendant la construction uniquement.
     * @param parent Parent Qt.
     */
    explicit WidgetPalette(
        const velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry& factoryRegistry,
        QWidget* parent = nullptr);
    ~WidgetPalette() override = default;

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
};

} // namespace velaryon::plan_window::overlay::palette
