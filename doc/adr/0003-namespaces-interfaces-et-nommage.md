# ADR-0003 — Namespaces, namespaces d'interface et nommage

- **Statut :** Acceptée, remplacée en partie par ADR-0017 (namespace = arborescence `src/`)
- **Date :** 2026-11-24

## Contexte
Les namespaces des diagrammes ne correspondaient pas aux dossiers, les interfaces étaient mélangées aux implémentations, et certains noms ne disaient pas ce qu'étaient les types (fabriques non nommées comme telles).

## Décision
- Namespace = arborescence (`doc/src/` et `src/` identiques).
- Les interfaces vivent dans un namespace (et dossier) dédié vu comme une « entrée » : il regroupe ce qu'il faut implémenter pour brancher un objet sur un module. Placement selon le module avec lequel l'implémentation interagit (imbriqué dans ce module, ou au niveau commun s'il sert à toute l'application). Exemples : `widget_logic_dialog::page_interface`, `features::ui::logic_widget_interface`, `plan_window::plan_widget_interface`.
- Appeler un chat un chat : une fabrique contient `Factory`, un registre `Registry`.
- Champs de structures en camelCase sans préfixe `_`.

## Alternatives écartées
- Namespace par fichier de regroupement : ne reflète pas l'appartenance logique.

## Conséquences et compromis
- Déplacements de fichiers quand un usage s'élargit (ex. `ILogicWidget` remonté au niveau `features::ui`).
