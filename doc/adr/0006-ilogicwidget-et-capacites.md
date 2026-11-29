# ADR-0006 — ILogicWidget et capacités des afficheurs

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
La fenêtre de logique doit savoir si un afficheur est paramétrable, et chaque page doit savoir si l'afficheur offre la capacité qu'elle édite.

## Décision
- `ILogicWidget` (interface marqueur, `features::ui::logic_widget_interface`) est implémentée par le View-Model d'un afficheur paramétrable. Commune à l'application : le plan s'en sert aussi.
- Les capacités sont les interfaces de `data_reader_interface` (ITelemetryChannelReader, IStateChannelReader, ICommandEmitter, IStateDisplay), testées par `dynamic_cast` dans chaque fabrique.
- Afficheur sans logique : double-clic sans effet, entrée « Paramétrer » grisée, aucune erreur.

## Alternatives écartées
- Afficher une erreur au double-clic sur un afficheur sans logique : refusé.
- Déclarer les pages côté afficheur : alourdit l'ajout d'un afficheur.

## Conséquences et compromis
- Capacités vérifiées à l'exécution seulement.
