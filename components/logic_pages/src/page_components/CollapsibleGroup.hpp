#pragma once

#include <QPointer>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

#include "page_components/Row.hpp"

namespace velaryon::logic_pages::page_components {

/**
 * @brief Groupe repliable d'une page (maquette : collapsible_group.py).
 *
 * En-tête (contenu fourni par la page, puis bouton ∨/∧ à droite) suivi des
 * lignes repliables. Déplié par défaut.
 */
class CollapsibleGroup : public QWidget {
    Q_OBJECT
public:
    /// @param parent Parent Qt.
    explicit CollapsibleGroup(QWidget* parent = nullptr);
    ~CollapsibleGroup() override = default;

    /**
     * @brief Ajoute un widget à l'en-tête, avant le bouton ∨/∧ (l'en-tête en devient le parent Qt).
     * @param widget Widget ajouté.
     * @param stretch Part de la largeur libre attribuée au widget (0 = taille naturelle).
     */
    void addHeaderWidget(QWidget& widget, int stretch = 0);

    /// Largeur du bouton ∨/∧ (pour aligner les lignes sur l'en-tête).
    static constexpr int TOGGLE_WIDTH = 30;

    /// @brief Ajoute une ligne repliable (le groupe en devient le parent Qt).
    void addRow(Row& row);

    /// @brief Déplie ou replie les lignes.
    void setExpanded(bool expanded);

    /// @brief Indique si les lignes sont dépliées.
    bool isExpanded() const;

private:
    QPointer<Row> m_header;
    QPointer<QWidget> m_body;
    QPointer<QVBoxLayout> m_bodyLayout;
    QPointer<QToolButton> m_toggle;
};

} // namespace velaryon::logic_pages::page_components
