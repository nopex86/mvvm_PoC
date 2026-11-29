valve_control_widget
================================================================

L'afficheur de contrôle de vanne.

Rôle
------------------------------------------------

Le seul afficheur du PoC : la position d'une vanne, le différentiel de pression à
ses bornes, et un bouton qui propose l'action contraire, bloqué pendant l'essai.
C'est l'exemple complet du découpage MVVM (:doc:`../../poc/mvvm`).

Contenu
------------------------------------------------

- :api:`ValveControlWidgetViewModel <velaryon::valve_control_widget::ValveControlWidgetViewModel>` : lit les données à chaque rafraîchissement, calcule la présentation, implémente les quatre capacités de paramétrage ;
- :api:`ValveControlWidget <velaryon::valve_control_widget::ValveControlWidget>` : la vue, qui recopie la :api:`présentation <velaryon::valve_control_widget::ValveControlWidgetPresentation>` ;
- :api:`ValveControlWidgetFactory <velaryon::valve_control_widget::ValveControlWidgetFactory>` : la fabrique, dérivée du modèle de :doc:`plan_widget_interface` ;
- la façade d'assemblage ``registerValveControlWidgets()``, qui enregistre un afficheur par :api:`préréglage <velaryon::valve_control_widget::ValveControlWidgetPreset>` (canaux par défaut, nom dans la palette).

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`plan_widget_interface`, :doc:`plan_widget_registry_interface`, :doc:`data_reader_interface`, :doc:`logic_widget_interface`, :doc:`view_model_provider_interface`, :doc:`data_interface`, :doc:`core`, Qt Widgets.
- **Utilisé par** : l'application.
- **Tests et démo** : démo ``valve_control_widget_demo``.

Voir aussi :doc:`../../poc/mvvm`. Décisions liées : :doc:`../../adr/0012-widget-de-controle-de-vanne`, :doc:`../../adr/0018-facades-d-assemblage`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/valve_control_widget.puml

Ownership
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/valve_control_widget_ownership.puml
