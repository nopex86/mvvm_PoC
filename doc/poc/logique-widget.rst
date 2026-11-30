Comment implémenter la logique d'un afficheur ?
================================================================

La question
------------------------------------------------

Un afficheur ne se contente pas de montrer une valeur : il calcule (la différence
de pression aux bornes de la vanne), il décide (la couleur de l'état, le
verrouillage pendant l'essai, l'action proposée par le bouton) et il agit (envoyer
une commande). Dans une architecture MVVM (:doc:`mvvm`), où placer cette logique,
et comment la vue en reçoit-elle le résultat ?

La réponse du PoC
------------------------------------------------

Toute la logique est dans le **View-Model**
(:api:`ValveControlWidgetViewModel <velaryon::valve_control_widget::ValveControlWidgetViewModel>`),
en trois temps :

- **lire** : à chaque rafraîchissement, il relit les dernières données du banc ;
- **décider** : il en calcule une **présentation** complète, dans une seule
  fonction ;
- **agir** : quand l'opérateur clique, il vérifie à nouveau que la commande est
  permise, puis l'envoie.

La vue ne fait que deux choses : elle reçoit la présentation et transmet le clic.

Lire et décider à chaque rafraîchissement
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Un seul ``QTimer`` à 30 Hz, créé par la racine de composition, est partagé par tous
les afficheurs. À chaque tic, le View-Model recalcule la présentation et ne la
signale que si elle diffère de la précédente :

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgetViewModel.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetViewModel.cpp
   :start-at: void ValveControlWidgetViewModel::refresh()
   :end-before: std::optional<std::uint64_t> ValveControlWidgetViewModel::latestStateValueId(

Les décisions sont toutes prises dans ``computePresentation()``. Par exemple, le
verrouillage pendant l'essai et l'action proposée par le bouton :

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgetViewModel.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetViewModel.cpp (computePresentation)
   :start-at: // Verrouillage par l'état de l'essai.
   :end-at: return presentation;
   :dedent: 4

.. uml:: sequences/rafraichissement-afficheur.puml
   :caption: Un tic du timer de rafraîchissement

Comment les données arrivent du banc jusqu'au View-Model, d'un thread à l'autre, est
expliqué dans :doc:`types-qt-cpp`.

Agir : la commande
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Le clic appelle ``requestCommand()``. Le View-Model refait ses vérifications plutôt
que de faire confiance à l'état du bouton : la vue a pu être affichée avec une
présentation d'il y a 33 ms.

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgetViewModel.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetViewModel.cpp
   :start-at: void ValveControlWidgetViewModel::requestCommand()
   :end-before: void ValveControlWidgetViewModel::regenerateStateValueColors()

L'envoi au banc n'est pas écrit (:doc:`limites`) : la commande est seulement
journalisée.

Ce que ce placement apporte
------------------------------------------------

- **La logique se teste sans fenêtre** : il suffit de donner au View-Model des
  *presenters* simulés et de lire ``presentation()`` (ces tests ne sont pas encore
  écrits).
- **Toute la logique d'affichage est en un seul endroit** : pour savoir pourquoi
  un bouton est grisé, on lit ``computePresentation()``, pas le code de la vue.
- **La logique est paramétrable** : les canaux lus, les couleurs des états et les
  états qui verrouillent l'afficheur ne sont pas écrits dans ce code, mais réglés
  par l'opérateur (:doc:`widgets-sans-code-en-dur`).

Compromis
------------------------------------------------

- **Un rafraîchissement par interrogation** (*polling*) : chaque afficheur relit ses
  données 30 fois par seconde, même si rien n'a changé. C'est simple et borne la
  charge de l'IHM quel que soit le débit du banc, mais le coût croît avec le nombre
  d'afficheurs.
- **Jusqu'à 33 ms de retard** entre l'arrivée d'une donnée et son affichage.
- **Une seule fonction de décision** : ``computePresentation()`` grossit avec chaque
  règle ajoutée. Pour un afficheur plus riche, elle se découpera en fonctions par
  aspect (état, télémétrie, commande), toujours dans le View-Model.

Décisions liées : :doc:`../adr/0009-interfaces-de-donnees-et-lecture-asynchrone`,
:doc:`../adr/0012-widget-de-controle-de-vanne`.
