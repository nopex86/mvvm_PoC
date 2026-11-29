L'architecture
================================================

Le PoC est découpé en **douze composants** CMake et une application. Un composant est
une bibliothèque (cible ``velaryon_<composant>``), un dossier
(``components/<composant>/``) et un namespace (``velaryon::<composant>``) : les trois
portent le même nom. Ses dépendances sont déclarées dans son ``CMakeLists.txt`` : un
composant ne voit les en-têtes que des composants qu'il déclare. C'est ce qui rend
l'architecture vérifiable : une dépendance qui ne figure pas dans les
``CMakeLists.txt``, donc sur le graphe généré, ne compile pas.

Les couches
------------------------------------------------

Les composants se rangent en cinq groupes, du plus stable (dont tout le monde
dépend) au plus concret :

- **Fondations** : :doc:`composants/core` (``Result``, buffer circulaire), en C++
  standard.
- **Données** : :doc:`composants/data_interface` décrit les canaux du banc et la
  façon de les lire ; :doc:`composants/data_simulation` en est une implémentation,
  le banc simulé. Les deux sont en C++ standard, sans Qt.
- **Interfaces d'IHM** : des composants faits seulement d'en-têtes, qui fixent les
  contrats entre les parties de l'IHM.

  - :doc:`composants/plan_widget_interface` : écrire un afficheur posable sur le
    plan ;
  - :doc:`composants/plan_widget_registry_interface` : le registre des afficheurs ;
  - :doc:`composants/logic_widget_interface` : marquer un afficheur paramétrable ;
  - :doc:`composants/data_reader_interface` : les capacités qu'une page de la
    fenêtre de logique paramètre ;
  - :doc:`composants/view_model_provider_interface` : obtenir le View-Model d'une
    vue sans connaître son type.

- **IHM** : :doc:`composants/plan_window` (le plan, son mode édition, la palette, le
  registre), :doc:`composants/widget_logic_dialog` (le cadre de la fenêtre de
  logique), :doc:`composants/logic_pages` (ses quatre pages) et
  :doc:`composants/valve_control_widget` (l'afficheur de contrôle de vanne).
- **Application** : ``apps/velaryon``, la racine de composition.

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

Le diagramme de référence : il est dessiné à la main, regroupe les composants par
couche et explique les intentions. Une flèche pleine est une dépendance publique,
une flèche pointillée une dépendance privée ; les flèches vers ``core`` sont omises
sauf pour les interfaces.

.. uml:: c3_components.puml

Composants (C3, généré par CMake)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Le même graphe, généré à partir des ``CMakeLists.txt`` : c'est ce que le code
déclare vraiment. Il est réduit aux dépendances directes (une dépendance déjà
impliquée par une autre est retirée). Le C3 fait main porte la date de sa dernière
synchronisation avec ce graphe : s'il a changé depuis, le C3 fait main est à
reprendre. Le graphe est large : cliquer dessus l'ouvre en pleine taille.

.. graphviz:: ../../doc-gen/cmake/targets_reduced.dot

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
