plan_widget_interface
================================================================

Écrire un afficheur posable sur le plan.

Rôle
------------------------------------------------

Tout ce que le plan, la palette et le mode édition savent d'un afficheur : sa
fabrique. Un nouveau type d'afficheur s'écrit dans son propre composant, contre
cette interface, sans modifier le plan.

Contenu
------------------------------------------------

- :api:`IPlanWidgetFactory <velaryon::plan_widget_interface::IPlanWidgetFactory>` : identifiant stable, nom pour la palette, taille par défaut, aperçu sans données, afficheur complet ;
- :api:`PlanWidgetFactory <velaryon::plan_widget_interface::PlanWidgetFactory>` : modèle qui écrit la partie répétitive d'une fabrique et vérifie à la compilation les contraintes sur la vue et le View-Model.

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`view_model_provider_interface`, :doc:`core`, Qt Widgets.
- **Utilisé par** : :doc:`plan_widget_registry_interface`, :doc:`plan_window`, :doc:`valve_control_widget`.
- **Tests et démo** : aucun ; les contraintes du modèle sont des ``static_assert``.

Voir aussi :doc:`../../poc/interface-versatile`. Décisions liées : :doc:`../../adr/0007-afficheurs-du-plan-et-fabriques`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/plan_widget_interface.puml
