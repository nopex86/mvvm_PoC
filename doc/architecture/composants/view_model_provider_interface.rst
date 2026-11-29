view_model_provider_interface
================================================================

Obtenir le View-Model d'une vue sans connaître son type.

Rôle
------------------------------------------------

Le plan embarque des ``QWidget`` dont il ne connaît pas le type. Pour savoir si
un afficheur est paramétrable, il lui faut son View-Model : une vue qui implémente
:api:`IViewModelProvider <velaryon::view_model_provider_interface::IViewModelProvider>` le
lui donne, sous forme de ``QObject*`` observé. Le composant ne dépend pas de Qt : il
déclare seulement la classe ``QObject``.

Contenu
------------------------------------------------

- :api:`IViewModelProvider <velaryon::view_model_provider_interface::IViewModelProvider>` : ``viewModel()`` renvoie le View-Model, ou ``nullptr`` s'il a été détruit.

Dépendances
------------------------------------------------

- **Dépend de** : aucune.
- **Utilisé par** : :doc:`plan_widget_interface` (le modèle de fabrique l'exige de la vue), :doc:`widget_logic_dialog`, :doc:`plan_window` (l'élément éditable lit le View-Model de son contenu), :doc:`valve_control_widget` (implémentation).
- **Tests et démo** : aucun.

Décisions liées : :doc:`../../adr/0007-afficheurs-du-plan-et-fabriques`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/view_model_provider_interface.puml
