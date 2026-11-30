Comment gérer la différence de types entre Qt et C++ ?
================================================================

La question
------------------------------------------------

L'IHM est écrite avec Qt (``QString``, ``QObject``, signaux), mais les données du
banc viendront d'un code réseau qui n'a aucune raison de dépendre de Qt, et qui
tournera dans ses propres threads. Où passe la frontière entre les deux mondes, et
qui convertit les types ?

La réponse du PoC
------------------------------------------------

La frontière est tracée par les **composants d'interface** : tout ce qui décrit les
données est en C++ standard, et la conversion vers Qt a lieu **à un seul endroit**,
dans le View-Model de l'afficheur.

=====================================  ====================  ================================
Couche                                 Types                 Thread
=====================================  ====================  ================================
Données (``data_interface``)           C++ standard          n'importe lequel
Capacités (``data_reader_interface``)  C++ standard          IHM uniquement
View-Model                             C++ et Qt             IHM
Vue                                    Qt                    IHM
=====================================  ====================  ================================

Des interfaces de données sans Qt
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Les composants ``data_interface`` et ``data_reader_interface`` ne dépendent que de
``core`` : le compilateur refuserait un ``QString`` dans leurs en-têtes. Les
identifiants sont des ``std::uint64_t``, les textes des ``std::string``, les
erreurs des ``Result<…, std::string>``.

.. literalinclude:: ../../components/data_interface/include/velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp
   :language: cpp
   :caption: data_interface/telemetry_data/ITelemetryChannelPresenter.hpp
   :start-at: class ITelemetryChannelPresenter {
   :end-before: /// @brief Tous les canaux de télémétrie

Le *presenter* est en lecture seule, appelable depuis n'importe quel thread, et
**renvoie des copies** : le View-Model n'a jamais de pointeur vers une donnée que le
thread émetteur pourrait modifier.

Deux threads qui ne se parlent pas
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Dans le banc simulé, chaque *presenter* a son thread émetteur, qui produit un
échantillon par canal deux fois par seconde. Il écrit sous un verrou exclusif ; les
lectures prennent un verrou partagé.

.. literalinclude:: ../../components/data_simulation/src/SimulatedTelemetryChannelPresenter.cpp
   :language: cpp
   :caption: data_simulation/SimulatedTelemetryChannelPresenter.cpp (écriture, thread émetteur)
   :start-at: void SimulatedTelemetryChannelPresenter::tick(
   :end-before: // Notification hors du verrou de données

.. literalinclude:: ../../components/data_simulation/src/SimulatedTelemetryChannelPresenter.cpp
   :language: cpp
   :caption: data_simulation/SimulatedTelemetryChannelPresenter.cpp (lecture, thread de l'IHM)
   :start-at: SimulatedTelemetryChannelPresenter::getLatestTelemetry(
   :end-before: Result<SimulatedTelemetryChannelPresenter::IdList, std::string>

Le View-Model ne s'abonne pas aux nouveaux échantillons : il **relit** la dernière
valeur à chaque rafraîchissement de l'IHM (30 Hz, voir :doc:`logique-widget`). Aucun signal Qt
ne traverse la frontière des threads, et aucun code Qt ne tourne dans le thread
émetteur. Les *observers* du *presenter* existent, mais sont réservés aux
traitements synchrones rapides (journalisation), appelés dans le thread émetteur.

.. uml:: sequences/mesure-vers-ihm.puml
   :caption: Un échantillon de pression, du thread émetteur au texte de ΔP

La conversion dans le View-Model
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Le View-Model lit les copies en types standard, calcule, puis produit les textes de
la vue en ``QString`` :

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgetViewModel.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetViewModel.cpp (computePresentation)
   :start-at: // Différentiel de pression.
   :end-before: // Verrouillage par l'état de l'essai.
   :dedent: 4

Dans l'autre sens, une page de la fenêtre de logique convertit ce que l'opérateur a
saisi (``QString``) en ``std::string`` avant d'appeler le *setter* de la capacité, et
convertit l'erreur reçue en ``QString`` pour l'afficher (voir
``StateChannelsPageViewModel::apply()`` dans :doc:`widgets-sans-code-en-dur`).

Compromis
------------------------------------------------

- **Des conversions** ``std::string`` ↔ ``QString`` à chaque rafraîchissement : un
  coût négligeable à 30 Hz pour quelques afficheurs, à mesurer avec un plan chargé.
- **Les erreurs ont deux types** : ``Result<…, std::string>`` sous la frontière,
  ``Result<…, QString>`` au-dessus. Le message est converti en remontant
  (:doc:`gestion-erreurs`).
- **Une valeur peut être relue sans avoir changé, ou un échantillon manqué** entre
  deux rafraîchissements : sans importance pour un afficheur, qui montre la
  dernière valeur, mais un graphique devra lire tous les échantillons
  (``getTelemetryIds``).
- **Les copies coûtent un peu de mémoire** et évitent toute question de durée de vie
  entre threads.

Décisions liées : :doc:`../adr/0004-result-pour-les-erreurs-bool-pour-les-verifications`,
:doc:`../adr/0009-interfaces-de-donnees-et-lecture-asynchrone`,
:doc:`../adr/0010-simulation-du-banc`,
:doc:`../adr/0011-interfaces-de-parametrage-des-afficheurs`.
