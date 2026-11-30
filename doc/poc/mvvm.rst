Le MVVM sur un cas concret
================================================================

La question
------------------------------------------------

Le patron MVVM (*Model-View-ViewModel*) sépare ce qu'on affiche de la façon de
l'afficher. Le principe est simple à énoncer, mais son intérêt n'apparaît que sur
un exemple : à quoi ressemble ce découpage sur un vrai afficheur, avec des données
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

La logique de l'afficheur (rafraîchissement, décisions, commande) est détaillée
dans :doc:`logique-widget`.

Ce que le découpage apporte
------------------------------------------------

- **La logique peut se tester sans fenêtre** : le View-Model ne connaît pas la vue
  (:doc:`logique-widget`).
- **La vue peut changer sans toucher à la logique** : un autre dessin de la vanne
  n'aurait qu'à lire la même présentation.
- **Le même View-Model sert à la fenêtre de logique** : c'est lui qui implémente les
  capacités paramétrées par les pages (:doc:`widgets-sans-code-en-dur`).
- **La palette affiche une vue sans View-Model** : le constructeur sans View-Model
  applique une présentation fixe, sans données.

Compromis
------------------------------------------------

- **Trois classes au lieu d'une** pour un afficheur : la vue, le View-Model et la
  présentation. Pour un afficheur de cette taille, c'est plus de fichiers qu'un
  ``QWidget`` qui ferait tout ; le gain vient dès qu'il faut tester la logique,
  changer le dessin ou paramétrer l'afficheur.
- **Pas de liaison de données automatique** (comme en QML) : la vue recopie la
  présentation à la main. Pour un afficheur de cette taille, c'est quelques lignes ;
  la structure de présentation rend la liste des champs explicite.

Décisions liées : :doc:`../adr/0012-widget-de-controle-de-vanne`.
