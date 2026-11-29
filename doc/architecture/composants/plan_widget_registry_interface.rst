plan_widget_registry_interface
================================================================

Le registre des afficheurs, en lecture et en écriture.

Rôle
------------------------------------------------

Sépare celui qui enregistre les fabriques (la façade d'assemblage d'un
afficheur) de ceux qui les lisent (le plan, la palette). Les deux interfaces sont
implémentées par le même objet, le registre de :doc:`plan_window`, mais chacun ne
reçoit que la vue dont il a besoin.

Contenu
------------------------------------------------

- :api:`IPlanWidgetFactoryRegistrar <velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistrar>` : enregistrer une fabrique (erreur si son identifiant est déjà pris) ;
- :api:`IPlanWidgetFactoryRegistry <velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry>` : retrouver une fabrique par identifiant, lister les fabriques.

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`plan_widget_interface`, :doc:`core`.
- **Utilisé par** : :doc:`plan_window` (implémentation et lecture), :doc:`valve_control_widget` (enregistrement).
- **Tests et démo** : aucun.

Voir aussi :doc:`../../poc/interface-versatile`. Décisions liées : :doc:`../../adr/0018-facades-d-assemblage`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/plan_widget_registry_interface.puml
