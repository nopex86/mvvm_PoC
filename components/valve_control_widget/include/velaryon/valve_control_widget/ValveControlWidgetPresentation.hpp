#pragma once

#include <QString>

namespace velaryon::valve_control_widget {

/**
 * @brief Ce qu'affiche le widget de contrôle de vanne.
 *
 * Recalculée à chaque rafraîchissement et comparée à la précédente pour
 * n'actualiser la vue qu'en cas de changement.
 */
struct ValveControlWidgetPresentation {
    QString title;              ///< Nom de la vanne (clé du canal source).
    QString stateText;          ///< Libellé de la position.
    QString stateColor;         ///< Couleur de la position et de la bordure (ex. "#1a73e8").
    QString pressureDeltaText;  ///< Texte du différentiel de pression.
    QString commandText;        ///< Libellé du bouton de commande.
    bool commandEnabled = false;  ///< Bouton actif.
    bool locked = false;          ///< Commandes bloquées par l'état de l'essai (widget grisé).

    bool operator==(const ValveControlWidgetPresentation& other) const = default;
};

} // namespace velaryon::valve_control_widget
