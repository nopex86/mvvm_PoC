#pragma once

#include <QFrame>
#include <QHBoxLayout>
#include <QPointer>

namespace velaryon::logic_pages::page_components {

/**
 * @brief Ligne horizontale d'une page, avec séparateur inférieur (maquette : row.py).
 *
 * objectName « row » (style du dialog), marges 8/4, espacement 12.
 */
class Row : public QFrame {
    Q_OBJECT
public:
    /// @param parent Parent Qt.
    explicit Row(QWidget* parent = nullptr);
    ~Row() override = default;

    /**
     * @brief Ajoute un widget à la fin de la ligne (la ligne en devient le parent Qt).
     * @param widget Widget ajouté.
     * @param stretch Part de la largeur libre attribuée au widget (0 = taille naturelle).
     */
    void addWidget(QWidget& widget, int stretch = 0);

    /// @brief Ajoute un espace fixe à la fin de la ligne. @param size Largeur en pixels.
    void addSpacing(int size);

    /// @brief Ajoute un espace extensible à la fin de la ligne.
    void addStretch();

    /**
     * @brief Insère un widget à une position donnée.
     * @param index Position dans la ligne (voir QBoxLayout::insertWidget).
     * @param widget Widget dont la ligne devient le parent Qt.
     * @param stretch Part de la largeur libre attribuée au widget (0 = taille naturelle).
     */
    void insertWidget(int index, QWidget& widget, int stretch = 0);

    /// @brief Nombre d'éléments de la ligne (widgets et espaces).
    int count() const;

private:
    QPointer<QHBoxLayout> m_layout;
};

} // namespace velaryon::logic_pages::page_components
