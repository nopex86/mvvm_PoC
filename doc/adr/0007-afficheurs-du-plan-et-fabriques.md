# ADR-0007 — Afficheurs du plan : item générique et fabriques

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
La maquette faisait dériver chaque afficheur d'`EditableWidgetItem`, et la palette comme le plan connaissaient les afficheurs concrets.

## Décision
- `EditableWidgetItem` est concret et générique : il embarque n'importe quel `QWidget` (proxy) et porte toute la logique d'édition ; il relaie le `IViewModelProvider` du widget embarqué.
- Un afficheur s'écrit en implémentant `IPlanWidgetFactory` (`typeId`, `displayName`, `defaultSize`, `createPreviewView` sans View-Model, `createWidget` vue + View-Model composés dans la fabrique), ou via le template `PlanWidgetFactory<TView, TViewModel>` (static_assert sur les deux constructeurs de la vue).
- Les fabriques sont enregistrées dans `PlanWidgetFactoryRegistry` (racine de composition) et consultées via `IPlanWidgetFactoryRegistry`.

## Alternatives écartées
- Héritage d'EditableWidgetItem par afficheur : couple l'édition aux afficheurs.
- Liste de paramètres + lambda (`WidgetType`) : refusé, on implémente une classe.
- Composition vue/View-Model hors de la fabrique : refusé.

## Conséquences et compromis
- La vue a deux constructeurs ; l'aperçu (sans View-Model) s'affiche « à vide ».
- Le static_assert impose la forme des constructeurs, pas leur contenu (discipline).
- `typeId` doit rester unique et stable (sauvegarde).
