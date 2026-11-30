data_reader_interface
================================================================

Les capacités de paramétrage d'un afficheur.

Rôle
------------------------------------------------

Les interfaces que le View-Model d'un afficheur implémente pour exposer sa
logique paramétrable, et que les pages de la fenêtre de logique utilisent. C++
standard, utilisées seulement dans le thread de l'IHM. Chaque interface est une
paire de *getters* et de *setters* : un *setter* met à jour une entrée existante et
renvoie une erreur si elle n'existe pas.

Contenu
------------------------------------------------

- :api:`IStateChannelReader <velaryon::data_reader_interface::state_data_reader::IStateChannelReader>` : canaux d'état lus et couleur de chaque état ;
- :api:`ITelemetryChannelReader <velaryon::data_reader_interface::telemetry_data_reader::ITelemetryChannelReader>` : canaux de télémétrie lus et leur arrondi ;
- :api:`ICommandEmitter <velaryon::data_reader_interface::state_data_reader::ICommandEmitter>` : commandes envoyées (canal et état demandé) ;
- :api:`IStateDisplay <velaryon::data_reader_interface::state_data_reader::IStateDisplay>` : états qui modifient l'affichage (ceux qui bloquent l'afficheur) ;
- les structures de paramètres échangées (``StateChannelParameters``, ``TelemetryChannelParameters``...).

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`core`.
- **Utilisé par** : :doc:`valve_control_widget` (implémentation), :doc:`logic_pages` (dépendance privée : les pages testent les capacités par ``dynamic_cast``).
- **Tests et démo** : aucun (contrats sans logique).

Voir aussi :doc:`../../poc/widgets-sans-code-en-dur`. Décisions liées : :doc:`../../adr/0006-ilogicwidget-et-capacites`, :doc:`../../adr/0011-interfaces-de-parametrage-des-afficheurs`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/data_reader_interface.puml
