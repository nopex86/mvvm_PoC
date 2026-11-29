# ADR-0005 — Fenêtre de logique : pages construites par des fabriques

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
La fenêtre de paramétrage d'un afficheur doit s'adapter à ce que l'afficheur sait faire, sans connaître son type concret.

## Décision
- `WidgetLogicDialogViewModel` reçoit le View-Model de l'afficheur (`QObject&`, gardé en `QPointer`) et des `IPageViewModelFactory` ; `WidgetLogicDialogView` reçoit des `IPageViewFactory`. Une page n'apparaît que si sa fabrique la juge pertinente (`isRelevantFor`).
- Le parent Qt passé aux fabriques devient propriétaire ; les fabriques renvoient `Result<QPointer<...>, QString>`.
- Boutons : Annuler (`reject`), Appliquer (`applyAll`), OK (`applyAll` puis `accept`). Chaque page garde une copie locale et ne la pousse vers l'afficheur que dans `apply()`.
- Pages : « State Ch », « Telemetry Ch », « Command Ch », « Display State Ch » (titres de la maquette) ; composants communs dans `page_components` ; arrondi en `QSpinBox`, couleurs via `QColorDialog` ; listes extensibles et fenêtre ouverte assez large pour lire les noms de canaux.

## Alternatives écartées
- Pages codées en dur dans la fenêtre : couple la fenêtre aux afficheurs.

## Conséquences et compromis
- Une fabrique peut exiger une capacité absente : la page n'apparaît simplement pas (vérifié à l'exécution, accepté).
