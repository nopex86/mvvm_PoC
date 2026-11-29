L'architecture
================================================

.. note:: Page à rédiger : présentation de l'architecture et des composants.

Composants (C3, fait main)
------------------------------------------------

.. uml:: c3_components.puml

Composants (C3, généré par CMake)
------------------------------------------------

Graphe des cibles CMake, réduit aux dépendances directes.

.. graphviz:: ../../doc-gen/cmake/targets_reduced.dot

Dépendances entre namespaces (clang-uml)
------------------------------------------------

.. uml:: ../../doc-gen/clang-uml/velaryon_packages.puml

Les composants
------------------------------------------------

.. toctree::
   :maxdepth: 1
   :glob:

   composants/*
