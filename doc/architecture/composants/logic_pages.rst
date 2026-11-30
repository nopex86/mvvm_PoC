logic_pages
================================================================

Les quatre pages de la fenêtre de logique.

Rôle
------------------------------------------------

Les pages « State Ch », « Telemetry Ch », « Command Ch » et « Display State Ch ».
Chacune paramètre une capacité de :doc:`data_reader_interface`, n'apparaît que si
l'afficheur l'implémente, et travaille sur une copie appliquée à la demande.

Contenu
------------------------------------------------

- pour chaque page, un View-Model, une vue et leurs deux fabriques, par exemple :api:`StateChannelsPageViewModel <velaryon::logic_pages::state_channel_page::StateChannelsPageViewModel>` et :api:`StateChannelsPageViewModelFactory <velaryon::logic_pages::state_channel_page::StateChannelsPageViewModelFactory>` ;
- des éléments de page partagés (``page_components`` : lignes, groupes repliables) ;
- la façade d'assemblage ``createPageFactories()``, qui renvoie les fabriques des quatre pages (:api:`PageFactories <velaryon::logic_pages::PageFactories>`).

Dépendances
------------------------------------------------

- **Dépend de** : :doc:`widget_logic_dialog`, :doc:`data_interface` (listes de canaux du banc), :doc:`core`, Qt Widgets ; :doc:`data_reader_interface` en privé.
- **Utilisé par** : l'application.
- **Tests et démo** : démo ``logic_pages_demo``.

Voir aussi :doc:`../../poc/widgets-sans-code-en-dur`. Décisions liées : :doc:`../../adr/0005-fenetre-de-logique-par-pages-et-fabriques`, :doc:`../../adr/0018-facades-d-assemblage`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/logic_pages.puml

Ownership
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/logic_pages_ownership.puml
