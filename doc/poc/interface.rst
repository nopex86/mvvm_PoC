L'interface
================================================

Captures de l'application C++ (``VelaryonV3``). Cliquer sur une image l'ouvre en
pleine taille.

Le plan
------------------------------------------------

.. image:: images/plan_interface.png
   :alt: Fenêtre « Plan » avec un afficheur de contrôle de vanne SV01

La fenêtre « Plan » est l'écran de l'opérateur. Elle contient ici un seul afficheur
de contrôle de vanne, **SV01** :

- le titre est le nom du canal de position de la vanne ;
- l'état (« FERMÉE ») vient du canal de position, et colore la bordure ;
- **ΔP** est la différence entre deux canaux de pression, amont et aval, arrondie au
  dixième ;
- le bouton propose l'action contraire de l'état courant : « Ouvrir » quand la vanne
  est fermée, « Fermer » quand elle est ouverte.

Les valeurs viennent du banc simulé et sont rafraîchies à 30 Hz. Le bouton « Edit »
passe le plan en mode édition.

La fenêtre est un simple widget (:api:`PlanWindow <velaryon::plan_window::PlanWindow>`) :
elle peut être embarquée dans un onglet ou un dock, et ouverte plusieurs fois. La
disposition des afficheurs est tenue par
:api:`PlanViewModel <velaryon::plan_window::plan::PlanViewModel>`, la vue ne fait
qu'afficher et relayer.

Le mode édition
------------------------------------------------

.. image:: images/overlay_interface.png
   :alt: Plan en mode édition, avec la palette ouverte à droite

En mode édition, une **palette** s'ouvre à droite (le bouton « > » la replie). Elle
liste les types d'afficheurs disponibles ; l'opérateur en pose un sur le plan en le
faisant glisser depuis la palette. L'aperçu de la palette (ici **SV22**) est dessiné
sans données : il est construit sans View-Model, d'où ses valeurs neutres (« Open »,
« ΔP : 0 bar »).

.. image:: images/overlay_interface_widget_displacement.png
   :alt: Afficheur sélectionné, entouré de son cadre et de ses poignées

Un afficheur sélectionné est entouré d'un cadre bleu à huit poignées : on le déplace
en le faisant glisser, on le redimensionne par ses poignées. Tout afficheur posé sur
le plan est embarqué dans le même élément générique
(:api:`EditableWidgetItem <velaryon::plan_window::plan::editable_item::EditableWidgetItem>`),
qui porte toute la logique d'édition : un nouvel afficheur n'a rien à écrire pour
être déplaçable et redimensionnable.

L'afficheur de contrôle de vanne
------------------------------------------------

.. image:: images/valve_control_widget.png
   :alt: Afficheur de contrôle de vanne grisé

L'afficheur se grise quand ses commandes sont bloquées : pendant l'essai, quand
l'état de l'essai est « armé » ou « tir », la vanne ne peut plus être commandée
depuis cet afficheur.

La fenêtre de logique
------------------------------------------------

Un double-clic sur un afficheur, ou l'entrée « Paramétrer » de son menu contextuel,
ouvre la fenêtre de paramétrage de sa logique. Elle est faite de **pages**, une par
capacité de l'afficheur : une page n'apparaît que si l'afficheur sait faire ce
qu'elle paramètre. Chaque page travaille sur une copie ; rien n'est envoyé à
l'afficheur avant « Appliquer » ou « OK », et « Annuler » abandonne les
modifications.

.. image:: images/widget_logic_page_state.png
   :alt: Page « State Ch » : canal de position et couleur de chaque état

**State Ch** : le canal d'état qui donne la position de la vanne (« SV01 — Vanne LOX
principale »), et la couleur de la bordure pour chacun de ses états.

.. image:: images/widget_logic_page_state_color_dialog.png
   :alt: Sélecteur de couleur ouvert pour l'état « FERMÉE »

La couleur d'un état se choisit avec le sélecteur de couleur de Qt.

.. image:: images/widget_logic_page_telemetry.png
   :alt: Page « Telemetry Ch » : canaux de pression amont et aval

**Telemetry Ch** : les canaux de pression amont et aval qui servent au calcul de ΔP,
et le nombre de décimales de chacun.

.. image:: images/widget_logic_page_command.png
   :alt: Page « Command Ch » : canal et état commandé des boutons Ouvrir et Fermer

**Command Ch** : pour chaque action du bouton (« Ouvrir », « Fermer »), le canal
commandé et l'état demandé.

.. image:: images/widget_logic_page_command_2.png
   :alt: Liste déroulante des canaux de commande disponibles

Les listes proposent les canaux du banc ; « non assigné » laisse l'action sans
canal.

.. image:: images/widget_logic_page_display_state.png
   :alt: Page « Display State Ch » : états de l'essai qui bloquent l'afficheur

**Display State Ch** : le canal d'état de l'essai (« TEST — État de l'essai ») et les
états qui bloquent l'afficheur (« ARMED », « FIRE »).

La fenêtre ne connaît pas le type concret de l'afficheur : elle reçoit son
View-Model et des fabriques de pages
(:api:`WidgetLogicDialogViewModel <velaryon::widget_logic_dialog::WidgetLogicDialogViewModel>`).
Comment une page sait si elle s'applique à un afficheur est expliqué dans
:doc:`widgets-sans-code-en-dur`.
