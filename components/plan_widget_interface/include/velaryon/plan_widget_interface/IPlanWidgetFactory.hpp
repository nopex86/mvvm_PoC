#pragma once

#include <memory>

#include <QSizeF>
#include <QString>
#include <QWidget>

#include "velaryon/core/result.hpp"

namespace velaryon::plan_widget_interface {

/**
 * @brief Fabrique d'un type d'afficheur posable sur le plan.
 *
 * Une fabrique par afficheur, partagée (std::shared_ptr) et enregistrée dans le
 * registre (IPlanWidgetFactoryRegistrar) par la façade d'assemblage de
 * l'afficheur, que la racine de composition appelle. Le plan, la palette et
 * l'overlay ne connaissent que cette interface, jamais l'afficheur concret.
 * Les dépendances du View-Model (presenters, timer...) sont passées au
 * constructeur de la fabrique concrète (std::shared_ptr, std::weak_ptr ou
 * référence observée), qui les transmet à chaque View-Model créé.
 */
class IPlanWidgetFactory {
public:
    virtual ~IPlanWidgetFactory() = default;

    /**
     * @brief Identifiant unique et stable du type d'afficheur.
     *
     * Sert à la sauvegarde du plan : il ne doit jamais changer.
     */
    virtual QString typeId() const = 0;

    /// @brief Nom affiché dans la palette.
    virtual QString displayName() const = 0;

    /// @brief Taille (coordonnées plan) donnée à l'afficheur lorsqu'il est déposé.
    virtual QSizeF defaultSize() const = 0;

    /**
     * @brief Crée une vue seule, sans View-Model, pour l'aperçu de la palette.
     *
     * Ne doit produire aucun effet de bord (pas d'abonnement, pas de timer...).
 * La vue renvoyée est capturée en image par la palette (WidgetPreview), puis
 * détruite.
     *
     * @return Ok(vue possédée par l'appelant) ou Err(message).
     */
    virtual velaryon::core::Result<std::unique_ptr<QWidget>, QString> createPreviewView() = 0;

    /**
     * @brief Crée l'afficheur complet : vue et View-Model composés.
     *
     * Le View-Model appartient à la vue (parent Qt). Si l'afficheur a une
     * logique paramétrable, la vue implémente IViewModelProvider et son
     * View-Model ILogicWidget. Le std::unique_ptr renvoyé est cédé au
 * QGraphicsProxyWidget de l'EditableWidgetItem qui l'affiche sur le plan.
     *
     * @return Ok(vue possédée par l'appelant) ou Err(message).
     */
    virtual velaryon::core::Result<std::unique_ptr<QWidget>, QString> createWidget() = 0;

protected:
    IPlanWidgetFactory() = default;
    IPlanWidgetFactory(const IPlanWidgetFactory&) = default;
    IPlanWidgetFactory& operator=(const IPlanWidgetFactory&) = default;
};

} // namespace velaryon::plan_widget_interface
