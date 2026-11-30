widget_logic_dialog
================================================================

Le cadre de la fenêtre de logique et le contrat de ses pages.

Rôle
------------------------------------------------

La fenêtre de paramétrage d'un afficheur, sans aucune page concrète : elle reçoit
des fabriques de pages et ne construit que celles qui s'appliquent à l'afficheur.
Le sous-namespace ``page_interface`` définit ce qu'une page doit fournir.

Contenu
------------------------------------------------

- :api:`WidgetLogicDialogViewModel <velaryon::widget_logic_dialog::WidgetLogicDialogViewModel>` : construit les pages pertinentes et les applique toutes (« Appliquer », « OK ») ;
- :api:`WidgetLogicDialogView <velaryon::widget_logic_dialog::WidgetLogicDialogView>` : la fenêtre (liste des pages, boutons) ;
- ``page_interface`` : :api:`BasePageViewModel <velaryon::widget_logic_dialog::page_interface::BasePageViewModel>` et :api:`BasePageView <velaryon::widget_logic_dialog::page_interface::BasePageView>`, :api:`IPageViewModelFactory <velaryon::widget_logic_dialog::page_interface::IPageViewModelFactory>` et :api:`IPageViewFactory <velaryon::widget_logic_dialog::page_interface::IPageViewFactory>`.

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`logic_widget_interface`, :doc:`view_model_provider_interface`, :doc:`core`, Qt Widgets.
- **Utilisé par** : :doc:`logic_pages` (les pages), :doc:`plan_window` (ouverture de la fenêtre).
- **Tests et démo** : démo ``widget_logic_dialog_demo``.

Voir aussi :doc:`../../poc/widgets-sans-code-en-dur`. Décisions liées : :doc:`../../adr/0005-fenetre-de-logique-par-pages-et-fabriques`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/widget_logic_dialog.puml

Ownership
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/widget_logic_dialog_ownership.puml
