data_simulation
================================================================

Le banc simulé : scénario d'essai et émetteurs.

Rôle
------------------------------------------------

Implémente les *presenters* de :doc:`data_interface` pour que l'IHM fonctionne sans
banc réel. Chaque *presenter* a son propre thread émetteur (2 Hz), comme le ferait
un futur thread réseau : l'IHM est déjà confrontée à des données qui arrivent de
façon asynchrone. Composant en C++ standard.

Contenu
------------------------------------------------

- :api:`TestBenchScenario <velaryon::data_simulation::TestBenchScenario>` : joue en boucle une séquence d'essai de 30 s (attente, armement, tir avec ouverture des vannes principales, mise en sécurité) et calcule les pressions qui en découlent ; fonctions pures du temps, sans état ;
- :api:`SimulatedTelemetryChannelPresenter <velaryon::data_simulation::SimulatedTelemetryChannelPresenter>` et :api:`SimulatedStateChannelPresenter <velaryon::data_simulation::SimulatedStateChannelPresenter>` : les émetteurs ; ils écrivent sous verrou exclusif et servent les lectures sous verrou partagé ;
- la façade d'assemblage ``startSimulatedBench()``, avec :api:`BenchConfiguration <velaryon::data_simulation::BenchConfiguration>` (canaux du banc par défaut : cinq pressions, quatre vannes, l'état de l'essai) et :api:`SimulatedBench <velaryon::data_simulation::SimulatedBench>` (les émetteurs démarrés, vus par leurs interfaces).

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`data_interface`, :doc:`core`, threads de la bibliothèque standard.
- **Utilisé par** : l'application seulement (racine de composition).
- **Tests et démo** : ``components/data_simulation/tests`` : presenters, thread émetteur, scénario et façade d'assemblage.

Décisions liées : :doc:`../../adr/0010-simulation-du-banc`, :doc:`../../adr/0018-facades-d-assemblage`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/data_simulation.puml

Ownership
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/data_simulation_ownership.puml
