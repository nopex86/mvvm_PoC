# ADR-0017 — Namespace = composant, arborescence par composant

- **Statut :** Acceptée
- **Date :** 2026-11-28

## Contexte
Les namespaces `features::ui::...` reflétaient l'arborescence `src/` (ADR-0003) et servaient à se repérer. Avec le découpage en composants (ADR-0016), le premier niveau de découpage devient le composant : le namespace doit continuer à servir de repère, mais au niveau du composant.

## Décision
- Namespace de projet unique `velaryon`. Premier niveau = composant : `velaryon::<composant>`, même nom que la cible CMake (`velaryon::<composant>`) et que le dossier (`components/<composant>/`).
- Sous le composant, les sous-namespaces reflètent l'organisation interne (ex. `velaryon::plan_window::overlay::palette`).
- Arborescence :
  - `components/<composant>/include/velaryon/<composant>/...` : en-têtes publics (le chemin sous `include/` est le miroir du namespace) ;
  - `components/<composant>/src/...` : implémentation et en-têtes privés ;
  - `components/<composant>/tests/...` : tests, si besoin ;
  - `apps/velaryon/main.cpp` : racine de composition.
- Pas de dossiers de rangement intermédiaires (`components/ui/...`).
- Une interface d'entrée utilisée par d'autres composants est un composant ; une interface qui ne sert qu'à l'intérieur d'un composant reste un sous-namespace (ex. `velaryon::widget_logic_dialog::page_interface`).
- La documentation (`doc/`) suit les composants (un dossier par composant).

## Alternatives écartées
- Garder les namespaces `features::ui::...` sous `components/<composant>/include/features/...` : rien à renommer, mais le nom du composant n'apparaît plus dans le namespace.
- Dossiers de rangement (`components/ui/...`) : un niveau de plus sans apport.

## Conséquences et compromis
- Remplace en partie ADR-0003 (règle « namespace = arborescence `src/` ») et la règle « `src/` = `doc/src/` » d'ADR-0002.
- Renommage complet des namespaces, includes, `using` et diagrammes (fait une seule fois, pendant le découpage).
- Le regroupement `features` / `ui` disparaît des noms.
