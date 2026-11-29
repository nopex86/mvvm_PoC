data_interface
================================================================

Les canaux d'état et de télémétrie du banc, et la façon de les lire.

Rôle
------------------------------------------------

Décrit les données du banc indépendamment de leur source : banc simulé
aujourd'hui, communication avec le banc réel demain. Composant fait seulement
d'en-têtes, en C++ standard : la future partie réseau, écrite sans Qt, pourra
l'implémenter.

Contenu
------------------------------------------------

- les types de données, copiés à chaque lecture : :api:`TelemetryChannel <velaryon::data_interface::telemetry_data::TelemetryChannel>` et :api:`Telemetry <velaryon::data_interface::telemetry_data::Telemetry>` (une mesure horodatée), :api:`StateChannel <velaryon::data_interface::state_data::StateChannel>`, :api:`StateValue <velaryon::data_interface::state_data::StateValue>` et :api:`State <velaryon::data_interface::state_data::State>` (un état discret : position d'une vanne, état de l'essai) ;
- les *presenters*, en lecture seule et appelables depuis n'importe quel thread : :api:`ITelemetryChannelPresenter <velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter>` et :api:`IStateChannelPresenter <velaryon::data_interface::state_data::IStateChannelPresenter>` ;
- les *observers*, appelés dans le thread émetteur et réservés aux traitements rapides comme la journalisation : :api:`ITelemetryChannelObserver <velaryon::data_interface::telemetry_data::ITelemetryChannelObserver>` et :api:`IStateChannelObserver <velaryon::data_interface::state_data::IStateChannelObserver>`.

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`core`.
- **Utilisé par** : :doc:`data_simulation` (implémentation), :doc:`logic_pages` (listes de canaux), :doc:`valve_control_widget` (lecture des valeurs).
- **Tests et démo** : pas de test propre (contrats sans logique) : ils sont exercés par les tests de :doc:`data_simulation`.

Voir aussi :doc:`../../poc/types-qt-cpp`. Décisions liées : :doc:`../../adr/0009-interfaces-de-donnees-et-lecture-asynchrone`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/data_interface.puml
