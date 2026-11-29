#pragma once

#include <QObject>
#include <QString>

#include "velaryon/core/result.hpp"

namespace velaryon::widget_logic_dialog::page_interface {

/**
 * @brief View-Model de base d'une page de la fenêtre de logique de widget.
 *
 * Chaque page concrète fournit son titre et la manière d'appliquer les
 * modifications saisies par l'utilisateur.
 */
class BasePageViewModel : public QObject {
    Q_OBJECT
public:
    /**
     * @brief Construit le View-Model.
     * @param parent Parent Qt propriétaire (convention QObject).
     */
    explicit BasePageViewModel(QObject* parent = nullptr);
    ~BasePageViewModel() override = default;

    /// @brief Titre de la page, affiché dans la liste d'onglets et en en-tête.
    virtual QString title() const = 0;

    /**
     * @brief Applique le contenu de la page sur le widget édité.
     * @return Ok(true) si l'application a réussi, Err(message) sinon.
     */
    virtual velaryon::core::Result<bool, QString> apply() = 0;
};

} // namespace velaryon::widget_logic_dialog::page_interface
