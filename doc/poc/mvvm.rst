Le MVVM sur un cas concret
================================================================

La question
------------------------------------------------

Le patron MVVM (*Model-View-ViewModel*) sépare ce qu'on affiche de la façon de
l'afficher. À quoi ressemble ce découpage sur un vrai afficheur, avec des données
qui changent en permanence et un bouton qui envoie une commande ?

La réponse du PoC
------------------------------------------------

L'afficheur de contrôle de vanne est découpé en trois parties :

- le **modèle** : les *presenters* du banc (:doc:`types-qt-cpp`), en C++ standard ;
- le **View-Model**
  (:api:`ValveControlWidgetViewModel <velaryon::valve_control_widget::ValveControlWidgetViewModel>`) :
  il lit les données, applique la logique (ΔP, couleur de l'état, verrouillage,
  action proposée) et produit une **présentation** ;
- la **vue**
  (:api:`ValveControlWidget <velaryon::valve_control_widget::ValveControlWidget>`) :
  un ``QWidget`` qui recopie la présentation dans ses libellés et relaie le clic du
  bouton. Elle ne prend aucune décision.

La présentation
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Tout ce que la vue affiche tient dans une structure : des textes, une couleur et
deux booléens.

.. literalinclude:: ../../components/valve_control_widget/include/velaryon/valve_control_widget/ValveControlWidgetPresentation.hpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetPresentation.hpp
   :start-at: struct ValveControlWidgetPresentation {
   :end-before: } // namespace

L'opérateur ``==`` par défaut permet au View-Model de ne prévenir la vue que si
quelque chose a changé.

Le rafraîchissement
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Un seul ``QTimer`` à 30 Hz, créé par la racine de composition, est partagé par tous
les afficheurs. À chaque tic, le View-Model recalcule la présentation et ne la
signale que si elle diffère de la précédente :

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgetViewModel.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetViewModel.cpp
   :start-at: void ValveControlWidgetViewModel::refresh()
   :end-before: std::optional<std::uint64_t> ValveControlWidgetViewModel::latestStateValueId(

Le verrouillage pendant l'essai et l'action proposée par le bouton sont décidés
dans ``computePresentation()`` :

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgetViewModel.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetViewModel.cpp (computePresentation)
   :start-at: // Verrouillage par l'état de l'essai.
   :end-at: return presentation;
   :dedent: 4

.. uml:: sequences/rafraichissement-afficheur.puml
   :caption: Un tic du timer de rafraîchissement

La vue
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

La vue se branche sur son View-Model à la construction : la présentation descend
par un signal, le clic remonte par un slot.

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidget.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidget.cpp
   :start-at: ValveControlWidget::ValveControlWidget(ValveControlWidgetViewModel& viewModel, QWidget* parent)
   :end-before: ValveControlWidgetViewModel* ValveControlWidget::viewModel() const

Appliquer la présentation n'est qu'une recopie, plus le choix des couleurs du style :

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidget.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidget.cpp
   :start-at: void ValveControlWidget::applyPresentation(
   :end-before: } // namespace

La commande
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

Ce que le découpage apporte
------------------------------------------------

- **La logique peut se tester sans fenêtre** : le View-Model ne connaît pas la vue ;
  il suffit de lui donner des *presenters* simulés et de lire ``presentation()``
  (ces tests ne sont pas encore écrits).
- **La vue peut changer sans toucher à la logique** : un autre dessin de la vanne
  n'aurait qu'à lire la même présentation.
- **Le même View-Model sert à la fenêtre de logique** : c'est lui qui implémente les
  capacités paramétrées par les pages (:doc:`logique-widget`).
- **La palette affiche une vue sans View-Model** : le constructeur sans View-Model
  applique une présentation fixe, sans données.

Compromis
------------------------------------------------

- **Un rafraîchissement par interrogation** (*polling*) : chaque afficheur relit ses
  données 30 fois par seconde, même si rien n'a changé. C'est simple et borne la
  charge de l'IHM quel que soit le débit du banc, mais le coût croît avec le nombre
  d'afficheurs.
- **Jusqu'à 33 ms de retard** entre l'arrivée d'une donnée et son affichage.
- **Pas de liaison de données automatique** (comme en QML) : la vue recopie la
  présentation à la main. Pour un afficheur de cette taille, c'est quelques lignes ;
  la structure de présentation rend la liste des champs explicite.

Décisions liées : :doc:`../adr/0009-interfaces-de-donnees-et-lecture-asynchrone`,
:doc:`../adr/0012-widget-de-controle-de-vanne`.
