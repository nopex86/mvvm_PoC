#pragma once

#include <optional>

#include <QFrame>
#include <QPixmap>
#include <QPoint>
#include <QString>

namespace velaryon::plan_window::overlay::palette {

/**
 * @brief Entrée de la palette, à glisser sur le plan.
 *
 * Affiche l'aperçu de l'afficheur (non cliquable) ou, à défaut, un rectangle
 * titré. Le glisser lance un QDrag (enfant Qt de l'entrée, le temps du
 * glisser) qui transporte WidgetMimeData::encode(typeId).
 */
class PaletteItem : public QFrame {
    Q_OBJECT
public:
    /**
     * @brief Construit l'entrée.
     * @param typeId Type de l'afficheur glissé.
     * @param displayName Nom affiché si aucun aperçu n'est disponible.
     * @param preview Aperçu ; nul = rectangle titré.
     * @param parent Parent Qt.
     */
    PaletteItem(const QString& typeId, const QString& displayName, const QPixmap& preview,
                QWidget* parent = nullptr);
    ~PaletteItem() override = default;

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QString m_typeId;
    std::optional<QPoint> m_pressPos;
};

} // namespace velaryon::plan_window::overlay::palette
