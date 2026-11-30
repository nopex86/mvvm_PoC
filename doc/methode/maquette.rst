Des croquis à la maquette
================================================================

Pour retrouver une vision d'ensemble (:doc:`demarche`), je suis reparti de ce que
l'opérateur voit : des croquis dessinés à la tablette, puis une maquette générée
par l'IA à partir de ces croquis. Cliquer sur une image l'ouvre en pleine taille.

Pourquoi une maquette en Python
------------------------------------------------

La maquette est écrite en Python avec PySide6, la version Python de Qt : elle
s'écrit et se modifie vite, mais n'utilise que des classes de Qt (``QGraphicsView``,
``QDialog``, feuilles de style...). Tout ce qu'elle montre peut donc être reproduit
à l'identique en C++ avec Qt. Elle ne contient **aucune logique métier** : les
contenus sont factices (« Nom Channel », « Couleur »), et rien n'est relié à des
données.

Les croquis
------------------------------------------------

Les pages de la fenêtre de logique ont été dessinées avant tout le reste : ce sont
elles qui disent ce qu'un afficheur doit savoir paramétrer.

.. image:: images/croquis_page_state.png
   :alt: Croquis de la page « State Ch » : canaux d'état repliables et couleur de chaque état

**State Ch** : un canal d'état par groupe repliable, avec la couleur de chacun de
ses états.

.. image:: images/croquis_page_telemetry.png
   :alt: Croquis de la page « Telemetry Ch »

**Telemetry Ch** : les canaux de télémétrie lus par l'afficheur.

.. image:: images/croquis_page_command.png
   :alt: Croquis de la page « Command Ch » : canal et état commandé par ligne

**Command Ch** : pour chaque commande, le canal et l'état demandé.

.. image:: images/croquis_page_display_state.png
   :alt: Croquis de la page « Display State Ch »

**Display State Ch** : les états qui modifient l'affichage.

La maquette
------------------------------------------------

Le plan
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. image:: images/maquette_plan.png
   :alt: Maquette : le plan avec un rectangle factice et un afficheur de vanne

Le plan, hors mode édition : un rectangle factice et un afficheur de vanne.

.. image:: images/maquette_edition.png
   :alt: Maquette : mode édition, afficheur sélectionné et palette ouverte

En mode édition : l'afficheur sélectionné, son cadre et ses huit poignées, et la
palette ouverte à droite, avec des aperçus.

La fenêtre de logique
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. image:: images/maquette_page_state.png
   :alt: Maquette : page « State Ch »

.. image:: images/maquette_page_telemetry.png
   :alt: Maquette : page « Telemetry Ch »

.. image:: images/maquette_page_command.png
   :alt: Maquette : page « Command Ch »

.. image:: images/maquette_page_display_state.png
   :alt: Maquette : page « Display State Ch »

Les quatre pages reprennent les croquis presque trait pour trait.

De la maquette au PoC
------------------------------------------------

La maquette a d'abord servi à **découper** : chaque élément visible est devenu un
élément logique, puis une partie de l'architecture. Plusieurs noms du PoC viennent
directement de la maquette :

- ``EditableWidgetItem`` : l'élément qui porte le déplacement et le
  redimensionnement de tout afficheur posé ;
- ``EditOverlay`` et la palette : les boutons et le panneau posés par-dessus le
  plan, sans le redimensionner ;
- ``WidgetLogicDialog`` et ses quatre pages : la fenêtre de logique.

Ce que le PoC a ajouté à la maquette :

- **des données** : le banc simulé et le rafraîchissement des afficheurs ;
- **le MVVM** : chaque élément de la maquette a été séparé en vue et View-Model ;
- **les capacités** : la maquette montre toujours les quatre pages, le PoC ne
  montre que celles qui s'appliquent à l'afficheur (:doc:`../poc/widgets-sans-code-en-dur`) ;
- **les fabriques et le registre** : la maquette crée ses afficheurs elle-même, le
  PoC les reçoit par des fabriques (:doc:`../poc/interface-versatile`).

Le résultat en C++ est présenté dans :doc:`../poc/interface`.
