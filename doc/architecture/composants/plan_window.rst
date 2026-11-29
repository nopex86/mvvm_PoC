plan_window
================================================================

Le plan, son mode édition, la palette et le registre des afficheurs.

Rôle
------------------------------------------------

L'écran de l'opérateur. Le plan affiche les afficheurs posés ; en mode édition,
l'opérateur en ajoute depuis la palette, les déplace, les redimensionne et ouvre leur
fenêtre de logique. Le composant ne connaît aucun afficheur concret : il ne voit
que des fabriques et des ``QWidget``.

Contenu
------------------------------------------------

- :api:`PlanWindow <velaryon::plan_window::PlanWindow>` : le widget de premier niveau (embarquable dans un onglet ou un dock), qui ouvre la fenêtre de logique et affiche les erreurs ;
- :api:`PlanViewModel <velaryon::plan_window::plan::PlanViewModel>` : la disposition des afficheurs, source de vérité du plan ; :api:`PlanView <velaryon::plan_window::plan::PlanView>` l'affiche et relaie les actions ;
- :api:`EditableWidgetItem <velaryon::plan_window::plan::editable_item::EditableWidgetItem>` : l'élément générique qui embarque un afficheur et porte sélection, déplacement et redimensionnement ;
- :api:`EditOverlay <velaryon::plan_window::overlay::EditOverlay>` et :api:`WidgetPalette <velaryon::plan_window::overlay::palette::WidgetPalette>` : le bouton « Edit » et la palette ;
- :api:`PlanWidgetFactoryRegistry <velaryon::plan_window::widget_catalog::PlanWidgetFactoryRegistry>` : le registre des fabriques ;
- :api:`IPlanLayoutStore <velaryon::plan_window::plan::layout_store_interface::IPlanLayoutStore>` : l'interface de sauvegarde de la disposition, définie mais pas encore implémentée.

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`plan_widget_interface`, :doc:`plan_widget_registry_interface`, :doc:`widget_logic_dialog`, :doc:`view_model_provider_interface`, :doc:`core`, Qt Widgets ; :doc:`logic_widget_interface` en privé.
- **Utilisé par** : l'application.
- **Tests et démo** : démo ``plan_window_demo``, avec des afficheurs factices.

Voir aussi :doc:`../../poc/interface-versatile`. Décisions liées : :doc:`../../adr/0007-afficheurs-du-plan-et-fabriques`, :doc:`../../adr/0008-plan-viewmodel-et-plan-window`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/plan_window.puml

Ownership
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/plan_window_ownership.puml
