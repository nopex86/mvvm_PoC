L'architecture
================================================

Le PoC est découpé en **douze composants** CMake et une application. Un composant est
une bibliothèque (cible ``velaryon_<composant>``), un dossier
(``components/<composant>/``) et un namespace (``velaryon::<composant>``) : les trois
portent le même nom. Ses dépendances sont déclarées dans son ``CMakeLists.txt`` : un
composant ne voit les en-têtes que des composants qu'il déclare. C'est ce qui rend
l'architecture vérifiable : une dépendance qui ne figure pas dans les
``CMakeLists.txt``, donc sur le graphe généré, ne compile pas.

Frontend et backend
------------------------------------------------

Les composants se rangent en deux parties, plus un composant commun :

- **Le backend**, en C++ standard, sans Qt : :doc:`composants/data_interface`
  décrit les canaux du banc et la façon de les lire ;
  :doc:`composants/data_simulation` en est une implémentation, le banc simulé. Le
  futur cœur d'acquisition prendra la place du banc simulé, derrière la même
  interface.
- **Le frontend**, l'IHM en Qt :

  - l'application ``apps/velaryon``, la racine de composition ;
  - les composants d'IHM : :doc:`composants/plan_window` (le plan, son mode
    édition, la palette, le registre), :doc:`composants/widget_logic_dialog` (le
    cadre de la fenêtre de logique), :doc:`composants/logic_pages` (ses quatre
    pages) et :doc:`composants/valve_control_widget` (l'afficheur de contrôle de
    vanne) ;
  - les interfaces d'IHM, faites seulement d'en-têtes, qui fixent les contrats
    entre ces composants : :doc:`composants/plan_widget_interface` (écrire un
    afficheur posable sur le plan), :doc:`composants/plan_widget_registry_interface`
    (le registre des afficheurs), :doc:`composants/logic_widget_interface`
    (marquer un afficheur paramétrable), :doc:`composants/data_reader_interface`
    (les capacités qu'une page de la fenêtre de logique paramètre) et
    :doc:`composants/view_model_provider_interface` (obtenir le View-Model d'une
    vue sans connaître son type).

- **Le composant commun** : :doc:`composants/core` (``Result``, buffer
  circulaire), en C++ standard, utilisé des deux côtés.

Les composants d'IHM ne dépendent du backend que par ``data_interface`` : ils ne
connaissent jamais l'origine des données. Seule l'application connaît le banc
simulé, qu'elle démarre et passe aux afficheurs.

Les règles
------------------------------------------------

- **Les dépendances descendent** : un composant ne dépend que de composants plus
  stables que lui, et il n'y a pas de cycle.
- **Les composants d'interface ne dépendent que de composants d'interface.** Le
  plan et l'afficheur de vanne ne se connaissent pas : les deux dépendent de
  ``plan_widget_interface`` et ``plan_widget_registry_interface``.
- **Une dépendance est publique ou privée** : publique si un type du composant
  utilisé apparaît dans un en-tête public, privée sinon. ``plan_window`` utilise
  ``ILogicWidget`` dans son implémentation seulement : ses utilisateurs n'en
  héritent pas.
- **Seule la racine de composition connaît les implémentations concrètes.**
  ``apps/velaryon/main.cpp`` assemble le banc simulé, les afficheurs et les pages
  par leurs **façades d'assemblage** (``startSimulatedBench``,
  ``registerValveControlWidgets``, ``createPageFactories``). Passer au banc réel
  revient à remplacer l'appel à ``startSimulatedBench`` par la façade du composant
  d'acquisition.
- **Les en-têtes publics de chaque composant sont compilés seuls**, avec les seules
  dépendances déclarées : un en-tête qui inclurait un composant non déclaré ne
  compile pas.

Les diagrammes
------------------------------------------------

Composants (C3, fait main)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Le diagramme de référence : il est dessiné à la main, sépare le frontend du
backend, distingue les interfaces (en violet) et l'exécutable (en bleu), et
explique les intentions dans des notes. Les flèches reprennent les styles du graphe CMake, rappelés dans la légende
de chaque vue :

- **trait plein** : dépendance publique ;
- **tirets** : dépendance d'un composant fait seulement d'en-têtes (bibliothèque
  ``INTERFACE``) ;
- **pointillés** : dépendance privée.

Comme le graphe généré, il montre toutes les dépendances déclarées : une flèche par
ligne de ``target_link_libraries``
(:doc:`../adr/0031-c3-sans-reduction-transitive`). Pour rester lisible, il est
dessiné en deux vues, et chaque dépendance figure dans l'une d'elles
(:doc:`../adr/0032-c3-fait-main-en-deux-vues`). La première montre les composants
et leurs dépendances entre eux :

.. uml:: c3_dependances.puml

La seconde montre les deux composants utilisés de partout :
``view_model_provider_interface``, par lequel une vue expose son View-Model, et
``core``.

.. uml:: c3_transverses.puml

Composants (C3, généré par CMake)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Le même graphe, généré à partir des ``CMakeLists.txt`` : c'est ce que le code
déclare vraiment, dépendance par dépendance. Chaque vue du C3 fait main porte la
date de sa dernière synchronisation avec ce graphe : s'il a changé depuis, les
deux vues sont à reprendre. Le graphe est large : cliquer dessus l'ouvre en pleine taille.

.. graphviz:: ../../doc-gen/cmake/targets.dot

Dépendances entre namespaces (clang-uml)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Généré à partir du code par clang-uml : les dépendances réelles entre namespaces,
y compris dans les implémentations. Comme un composant est un namespace, ce
diagramme recoupe les deux précédents.

.. uml:: ../../doc-gen/clang-uml/velaryon_packages.puml

Les composants
------------------------------------------------

Chaque page décrit le rôle du composant, son contenu, ses dépendances, puis ses
diagrammes générés : diagramme de classes et, pour les composants qui possèdent des
objets d'autres composants, diagramme de possession (*ownership*).

.. toctree::
   :maxdepth: 1
   :glob:

   composants/*

Décisions liées : :doc:`../adr/0016-decoupage-en-composants-cmake`,
:doc:`../adr/0017-namespace-egal-composant`,
:doc:`../adr/0018-facades-d-assemblage`,
:doc:`../adr/0023-controle-des-en-tetes-par-composant`,
:doc:`../adr/0024-ownership-inter-composants-et-graphe-reduit`,
:doc:`../adr/0025-organisation-du-depot`.
