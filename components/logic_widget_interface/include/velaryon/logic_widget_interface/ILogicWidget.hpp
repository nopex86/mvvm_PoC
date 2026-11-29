#pragma once

namespace velaryon::logic_widget_interface {

/**
 * @brief Marque un afficheur dont la logique est paramétrable.
 *
 * Interface commune à l'application : le plan s'en sert pour savoir si un
 * afficheur est paramétrable (double-clic, menu « Paramétrer »), la fenêtre de
 * logique pour construire ses pages.
 * Implémentée par le View-Model d'un afficheur (qui est aussi un QObject).
 * La fenêtre de logique n'accepte que les objets qui l'implémentent ; chaque
 * fabrique de page vérifie ensuite elle-même les capacités dont elle a besoin
 * (dynamic_cast vers IStateChannelReader, ITelemetryChannelReader...), de sorte
 * que les pages proposées s'ajustent à ce que l'afficheur sait faire.
 * Interface marqueur : aucun membre, aucune possession.
 */
class ILogicWidget {
public:
    virtual ~ILogicWidget() = default;

protected:
    ILogicWidget() = default;
    ILogicWidget(const ILogicWidget&) = default;
    ILogicWidget& operator=(const ILogicWidget&) = default;
};

} // namespace velaryon::logic_widget_interface
