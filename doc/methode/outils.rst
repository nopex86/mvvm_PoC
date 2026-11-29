Les outils
================================================================

Une règle a guidé le choix des outils : **pas de script maison à maintenir**. Chaque
besoin (vérifier l'architecture, dessiner un diagramme, publier la documentation)
est couvert par un outil existant et sa configuration, jamais par du code écrit
pour l'occasion (:doc:`../adr/0020-diagrammes-generes-depuis-le-code`).

Vue d'ensemble
------------------------------------------------

.. list-table::
   :header-rows: 1
   :widths: 22 48 30

   * - Outil
     - Rôle dans le projet
     - Produit
   * - CMake
     - Construction, découpage en composants, dépendances déclarées, contrôle
       des en-têtes publics
     - bibliothèques, application, démos, tests
   * - CMake ``--graphviz`` et ``tred``
     - Graphe des cibles, réduit aux dépendances directes : le C3 généré
     - ``doc-gen/cmake/*.dot``
   * - clang-uml
     - Diagrammes de classes, de possession et de namespaces, lus dans le code
       par le compilateur
     - ``doc-gen/clang-uml/*.puml``
   * - PlantUML
     - Dessin des diagrammes UML : générés, C3 fait main, séquences
     - SVG du site
   * - Graphviz
     - Dessin du graphe des cibles
     - SVG du site
   * - Doxygen
     - Référence de l'API, tirée des commentaires des en-têtes
     - ``/api/`` du site
   * - Sphinx
     - Documentation rédigée, ADR, diagrammes, liens vers la référence de l'API
     - le site
   * - reStructuredText, Markdown
     - Formats des pages rédigées et des ADR
     - sources de ``doc/``
   * - GitHub Actions, GitHub Pages
     - Construction et publication du site à chaque push
     - le site en ligne
   * - Claude Code
     - Assistant de programmation : écriture du code, des configurations et de la
       documentation, à partir des conceptions validées
     - code, ADR, pages

La construction : CMake
------------------------------------------------

CMake ne sert pas qu'à compiler : il porte l'architecture. Chaque composant est une
cible qui déclare ses dépendances (:doc:`../architecture/index`) ; un composant ne
voit que les en-têtes des composants qu'il déclare. Deux fonctions communes
complètent chaque ``CMakeLists.txt`` de composant :

- ``add_component_header_check`` compile tous les en-têtes publics du composant
  ensemble, avec ses seules dépendances, dans le build normal : un en-tête qui
  oublie un ``#include`` ou dépend d'un composant non déclaré ne compile pas
  (principe du test « headersclean » de Qt,
  :doc:`../adr/0023-controle-des-en-tetes-par-composant`) ;
- ``add_component_docs`` déclare la cible qui génère les diagrammes du composant
  (:doc:`../adr/0022-diagrammes-par-composant`).

Les *presets* (``CMakePresets.json``) fixent les configurations Windows (Qt, MinGW)
et macOS, et les presets ``docs-windows`` / ``docs-macos`` génèrent toute la
documentation tirée du code.

Les diagrammes tirés du code : CMake, clang-uml
------------------------------------------------

Trois diagrammes sont **générés** à partir du code, donc toujours fidèles :

- le **graphe des cibles** (``cmake --graphviz``), réduit par ``tred`` (outil de
  Graphviz) aux dépendances directes : c'est le C3 généré ;
- pour chaque composant, un **diagramme de classes** et, pour les composants qui
  ont une implémentation, un **diagramme de possession** (composition,
  agrégation, association), produits par clang-uml ;
- les **dépendances entre namespaces**, produites par clang-uml.

clang-uml lit le code avec le compilateur Clang : il voit les vrais types, y compris
dans les implémentations, là où un outil qui lit le texte se tromperait. Sa
configuration est un modèle (``doc-gen/clang-uml.yml.in``) qui ne cite aucun
composant : ajouter un composant ne demande qu'une ligne dans son
``CMakeLists.txt``.

La génération est longue (une dizaine de minutes, et jusqu'à 2 Go de mémoire par
composant) : elle tourne en local, à la demande, et ses sources ``.puml`` et
``.dot`` sont commitées. Le site les dessine en SVG à chaque construction.

Les diagrammes faits main : PlantUML
------------------------------------------------

Seuls deux types de diagrammes restent dessinés à la main, parce qu'ils disent une
**intention** que le code ne contient pas : le C3 de référence
(``doc/architecture/c3_components.puml``) et les diagrammes de séquence des pages
« Le PoC ». Ils sont écrits en PlantUML, donc versionnés comme du texte, relus dans
un diff, et dessinés par le site comme les diagrammes générés
(:doc:`../adr/0027-documentation-redigee-et-diagrammes-dessines-par-le-site`).

La référence de l'API : Doxygen
------------------------------------------------

Les en-têtes publics sont commentés au format Doxygen : rôle de chaque classe,
possession, erreurs renvoyées. Doxygen en tire la référence de l'API, publiée dans
``/api/`` du site, avec un diagramme de classes par classe. Le commentaire est écrit
une fois, à côté du code qu'il décrit, et l'éditeur l'affiche au survol.

Le site : Sphinx et GitHub
------------------------------------------------

Sphinx assemble la documentation rédigée (reStructuredText), les ADR (Markdown, par
l'extension ``myst-parser``) et les diagrammes (``sphinxcontrib-plantuml`` et
l'extension Graphviz). L'extension ``sphinxcontrib-doxylink`` relie une page
rédigée à la référence Doxygen d'une classe, et les extraits de code sont relus
dans les sources à chaque construction
(:doc:`../adr/0030-extraits-de-code-dans-la-documentation`).

Le site est construit et publié par GitHub Actions à chaque push sur ``main``,
sur une machine virtuelle : rien n'est à installer en local. Sphinx tourne en mode
strict : un lien cassé, un extrait introuvable ou une erreur de syntaxe bloquent la
publication, et l'avertissement apparaît dans le résumé du run
(:doc:`../adr/0026-site-sphinx-et-doxygen-sur-github-pages`).

L'assistant de programmation : Claude Code
------------------------------------------------

Le code, les configurations et une grande partie de la documentation ont été écrits
avec Claude Code, un assistant de programmation. Le partage des rôles :

- **la conception est humaine** : découpage, interfaces, choix techniques. Chaque
  décision est discutée, puis consignée dans un ADR ;
- **l'assistant écrit**, en suivant des consignes écrites (règles d'architecture,
  de programmation, vérifications après génération) tenues dans un dépôt à part ;
- **les outils vérifient** : le compilateur, le contrôle des en-têtes, les
  diagrammes générés et le mode strict de Sphinx relisent ce que l'assistant a
  écrit.

La documentation tirée du code a remplacé un premier réflexe : demander à l'IA de
tenir les diagrammes à jour. Les outils dédiés le font mieux, et sans coût
(:doc:`demarche`).
