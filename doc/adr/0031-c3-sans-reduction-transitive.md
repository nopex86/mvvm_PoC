# ADR-0031 — C3 sans réduction transitive

- **Statut :** Acceptée
- **Date :** 2026-11-30

## Contexte
L'ADR-0024 réduisait le graphe des cibles CMake avec `tred` : si A → B → C, la flèche directe A → C disparaissait. Le but était un C3 plus clair. À la relecture du C3 fait main, aligné sur ce graphe réduit, la réduction s'est révélée trompeuse :
- `plan_widget_interface` semblait n'être utilisée que par le registre, alors que `plan_window` et `valve_control_widget` en dépendent directement ;
- `plan_window` et `valve_control_widget` semblaient ne pas dépendre de `view_model_provider_interface`, alors qu'ils l'utilisent ;
- la dépendance **privée** `plan_window → logic_widget_interface` était cachée, parce que `widget_logic_dialog` dépend aussi de `logic_widget_interface`.

Le graphe réduit montre qui *peut atteindre* quoi, pas qui *utilise* quoi. Or CMake propage les dépendances publiques : une dépendance directe oubliée dans un `CMakeLists.txt` compile quand même si elle est atteinte par un autre chemin. Le C3 réduit ne permet pas de la voir.

## Décision
- **Le C3 montre toutes les dépendances déclarées** (`target_link_libraries`), sans réduction : le C3 généré de référence est `doc-gen/cmake/targets.dot`, tel que CMake le produit.
- La réduction par `tred` est retirée de la cible `docs` : `targets_reduced.dot` n'est plus produit ni versionné, et `targets.png` est dessiné à partir de `targets.dot`.
- L'option Graphviz `concentrate`, posée par l'ADR-0024, est retirée des options du graphe (`doc-gen/CMakeGraphVizOptions.cmake`) : avec toutes les dépendances, elle fusionnait les flèches en troncs communs où l'on ne voyait plus qui dépend de quoi. Chaque flèche est tracée seule.
- Le C3 fait main suit le même principe : une flèche par dépendance déclarée, avec le style de CMake (plein : publique ; tirets : composant d'en-têtes ; pointillés : privée). Sa lisibilité se travaille par la disposition et les regroupements, pas en retirant des flèches.
- Remplace la partie « graphe réduit » de l'ADR-0024 (la partie ownership reste valable) et la référence à `targets_reduced.dot` de l'ADR-0025 (le principe de synchronisation reste valable).

## Alternatives écartées
- **Garder le graphe réduit** : lisible, mais il cache des dépendances réelles, y compris privées.
- **Afficher les deux graphes** : deux C3 générés à comparer au C3 fait main, pour une information que le graphe complet contient déjà.
- **Réduire seulement les flèches vers `core`** : demanderait un filtrage maison du graphe (pas de scripts maison, ADR-0020).

## Conséquences et compromis
- Le C3 compte 32 dépendances au lieu de 22 : plus chargé, mais chaque flèche correspond à une ligne d'un `CMakeLists.txt`.
- Comparer le C3 fait main au C3 généré redevient une comparaison flèche à flèche avec les `target_link_libraries`.
- Graphviz n'a plus besoin de fournir `tred`.
- Le C3 fait main a reçu les 10 dépendances qui manquaient.
