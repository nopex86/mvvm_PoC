logic_widget_interface
================================================================

Le marqueur d'un afficheur paramétrable.

Rôle
------------------------------------------------

Une seule interface, sans membre : :api:`ILogicWidget <velaryon::logic_widget_interface::ILogicWidget>`.
Le View-Model d'un afficheur l'implémente pour dire « je suis paramétrable ». Le plan
s'en sert pour activer le double-clic et l'entrée « Paramétrer » ; la fenêtre de
logique n'accepte que les objets qui l'implémentent. Les capacités elles-mêmes sont
dans :doc:`data_reader_interface`.

Contenu
------------------------------------------------

- :api:`ILogicWidget <velaryon::logic_widget_interface::ILogicWidget>` : interface marqueur.

Dépendances
------------------------------------------------

- **Dépend de** : aucune.
- **Utilisé par** : :doc:`valve_control_widget` (implémentation), :doc:`widget_logic_dialog`, :doc:`plan_window` (dépendance privée).
- **Tests et démo** : aucun.

Voir aussi :doc:`../../poc/widgets-sans-code-en-dur`. Décisions liées : :doc:`../../adr/0006-ilogicwidget-et-capacites`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/logic_widget_interface.puml
