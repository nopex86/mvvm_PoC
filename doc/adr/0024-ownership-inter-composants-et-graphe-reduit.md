# ADR-0024 — Ownership vers les autres composants et graphe des composants réduit

- **Statut :** Acceptée, remplacée en partie par ADR-0031
- **Date :** 2026-11-29

## Contexte
- Les diagrammes d'ownership (ADR-0022) étaient limités au namespace du composant : une association vers un autre composant n'apparaissait nulle part. Exemple : `ValveControlWidgetViewModel` garde ses presenters (`IStateChannelPresenter`, `ITelemetryChannelPresenter`, composant `data_interface`) en membres ; le diagramme de classes filtre les associations et celui d'ownership filtrait les autres composants, donc ce lien n'était dessiné dans aucun des deux.
- Le graphe des cibles CMake (C3 généré) était trop chargé : flèches redondantes (A → C alors que A → B → C), et douze cibles `<composant>_headers` (ADR-0023) en plus.

## Décision
- Modèle `component_ownership` : namespaces `velaryon` entier au lieu du seul composant (toujours composition, agrégation, association ; classes isolées retirées).
- Graphe CMake :
  - cibles OBJECT masquées (`GRAPHVIZ_OBJECT_LIBS FALSE`), donc plus de `<composant>_headers` ;
  - flèches parallèles fusionnées (`concentrate = true`) ;
  - réduction transitive avec `tred` (outil de Graphviz, déjà installé avec `dot`) dans la cible `docs`, avant le rendu PNG : `doc-gen/cmake/targets.dot` (complet) puis `targets_reduced.dot` (réduit) puis `targets.png`.

## Alternatives écartées
- Ne garder que les relations qui partent du composant, avec le mode de filtrage « advanced » de clang-uml : dans ce mode, clang-uml perd des relations (dont les presenters), pas fiable.
- Mettre les associations dans le diagramme de classes : mélange dépendances et ownership, contraire à la convention de séparation.
- Masquer `core` du graphe : la réduction transitive suffit à le désencombrer, et il reste visible.

## Conséquences et compromis
- Les diagrammes d'ownership montrent aussi des relations internes aux composants voisins dont les en-têtes sont inclus (par exemple `BasePageView → BasePageViewModel`, de `widget_logic_dialog`, dans celui de `plan_window`) ; elles restent rangées dans le package de leur composant.
- Le graphe réduit ne montre plus une dépendance directe déclarée lorsqu'elle est aussi atteinte par un autre chemin (par exemple `valve_control_widget → core`) : il montre la structure, pas la liste exacte des `target_link_libraries`. Le graphe complet reste dans `targets.dot`.
- La légende ajoutée par CMake reste affichée : aucune option ne la retire.
- Graphviz doit fournir `tred` en plus de `dot` (c'est le cas des installations standard, Windows et macOS).
