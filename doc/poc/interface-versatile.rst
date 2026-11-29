Comment garantir une interface versatile ?
================================================================

La question
------------------------------------------------

Le plan doit accueillir des afficheurs de types variés : aujourd'hui un contrôle de
vanne, demain des jauges, des graphiques, des voyants. Chaque nouveau type ne doit
demander **aucune modification** du plan, de la palette ni du mode édition. Ces
derniers ne doivent donc jamais connaître un afficheur concret.

La réponse du PoC
------------------------------------------------

Le plan ne voit un afficheur qu'à travers sa **fabrique**. Une fabrique par type
d'afficheur est enregistrée au démarrage dans un **registre** ; le plan, la palette
et l'overlay d'édition ne manipulent que l'interface de la fabrique et un
``QWidget``. Tout ce qui est commun aux afficheurs posés (sélection, déplacement,
redimensionnement) est porté par un seul élément générique.

L'interface de la fabrique
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

:api:`IPlanWidgetFactory <velaryon::plan_widget_interface::IPlanWidgetFactory>`
est tout ce que le plan sait d'un afficheur : un identifiant stable (pour la future
sauvegarde du plan), un nom pour la palette, une taille par défaut, un aperçu sans
données et l'afficheur complet.

.. literalinclude:: ../../components/plan_widget_interface/include/velaryon/plan_widget_interface/IPlanWidgetFactory.hpp
   :language: cpp
   :caption: plan_widget_interface/IPlanWidgetFactory.hpp
   :start-at: class IPlanWidgetFactory {
   :end-before: protected:

Le type renvoyé est un ``QWidget`` : le plan n'a besoin de rien de plus pour
l'afficher. L'aperçu est construit **sans View-Model** : il ne s'abonne à aucune
donnée, il est dessiné une fois en image par la palette puis détruit.

Écrire une fabrique en quelques lignes
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Le modèle
:api:`PlanWidgetFactory <velaryon::plan_widget_interface::PlanWidgetFactory>`
écrit la partie répétitive d'une fabrique : créer le View-Model, créer la vue avec
ce View-Model, puis confier le View-Model à la vue (parent Qt). Les contraintes
qu'un afficheur doit respecter sont vérifiées **à la compilation** :

.. literalinclude:: ../../components/plan_widget_interface/include/velaryon/plan_widget_interface/PlanWidgetFactory.hpp
   :language: cpp
   :caption: plan_widget_interface/PlanWidgetFactory.hpp
   :start-at: template <typename TView, typename TViewModel>
   :end-before: protected:

L'afficheur de vanne n'a plus qu'à créer son View-Model avec ses dépendances, que
la racine de composition a passées au constructeur de sa fabrique :

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgetFactory.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetFactory.cpp
   :start-at: ValveControlWidgetFactory::createViewModel()
   :end-before: } // namespace

L'enregistrement
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Seule la racine de composition (``apps/velaryon/main.cpp``) choisit les afficheurs
de l'application. Elle appelle la **façade d'assemblage** du composant de
l'afficheur, qui crée une fabrique par afficheur préparamétré et l'enregistre :

.. literalinclude:: ../../apps/velaryon/main.cpp
   :language: cpp
   :caption: apps/velaryon/main.cpp
   :start-at: // Afficheurs disponibles dans la palette.
   :end-before: // Pages de la fenêtre de logique
   :dedent: 4

.. literalinclude:: ../../components/valve_control_widget/src/ValveControlWidgets.cpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgets.cpp
   :start-at: velaryon::core::Result<bool, QString> registerValveControlWidgets(
   :end-before: } // namespace

La façade reçoit le registre en écriture
(:api:`IPlanWidgetFactoryRegistrar <velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistrar>`) ;
le plan et la palette le reçoivent en lecture
(:api:`IPlanWidgetFactoryRegistry <velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistry>`).
Les deux interfaces vivent dans un composant d'interface : l'afficheur ne dépend
pas du plan, ni le plan de l'afficheur.

Poser un afficheur sur le plan
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Quand l'opérateur dépose un aperçu de la palette, la vue transmet l'identifiant du
type au View-Model du plan, qui tient la disposition. Le View-Model annonce le
nouvel afficheur ; la vue demande alors l'afficheur à la fabrique et l'embarque dans
un
:api:`EditableWidgetItem <velaryon::plan_window::plan::editable_item::EditableWidgetItem>`.

.. uml:: sequences/ajout-afficheur.puml
   :caption: Dépôt d'un afficheur de contrôle de vanne depuis la palette

.. literalinclude:: ../../components/plan_window/src/plan/PlanView.cpp
   :language: cpp
   :caption: plan_window/plan/PlanView.cpp
   :start-at: void PlanView::onWidgetAdded(
   :end-before: // La scène devient propriétaire de l'item

``EditableWidgetItem`` ne connaît que le ``QWidget`` qu'il embarque. Il porte le
cadre de sélection, les huit poignées, le déplacement et le redimensionnement, et
signale chaque géométrie modifiée au View-Model du plan : un nouvel afficheur n'a
rien à écrire pour être éditable.

Ajouter un type d'afficheur
------------------------------------------------

Pour un nouveau type d'afficheur, on écrit, dans son propre composant :

#. sa vue (un ``QWidget`` qui expose son View-Model) et son View-Model ;
#. sa fabrique, en dérivant de ``PlanWidgetFactory<Vue, ViewModel>`` ;
#. sa façade d'assemblage, qui enregistre la fabrique ;

puis on appelle la façade dans ``main.cpp``. Le plan, la palette, l'overlay et le
registre ne changent pas.

Compromis
------------------------------------------------

- **Le plan ne peut rien demander de spécifique à un afficheur** : tout ce qu'il
  doit savoir passe par ``IPlanWidgetFactory``. Une nouvelle exigence commune (par
  exemple une taille minimale) modifie l'interface et donc toutes les fabriques.
- **Le View-Model est possédé par la vue, par le mécanisme de parent de Qt** : la
  fabrique doit céder la propriété du ``std::unique_ptr`` au bon moment
  (``release()`` après ``setParent()``). C'est le seul endroit où la propriété
  change de mécanisme ; le modèle ``PlanWidgetFactory`` l'écrit une fois pour
  toutes.
- **L'aperçu est une vraie vue**, construite sans View-Model : la vue doit accepter
  de s'afficher sans données, ce qui n'est vérifié que par la relecture.

Décisions liées : :doc:`../adr/0007-afficheurs-du-plan-et-fabriques`,
:doc:`../adr/0008-plan-viewmodel-et-plan-window`,
:doc:`../adr/0018-facades-d-assemblage`.
