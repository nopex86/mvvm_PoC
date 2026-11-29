# ADR-0009 — Interfaces de données et lecture asynchrone

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Les données du banc (états, télémétrie) arriveront de plusieurs threads réseau ; l'UI et la journalisation les consomment différemment.

## Décision
- `IStateChannelPresenter` / `ITelemetryChannelPresenter` en C++ standard, lecture seule, appelables depuis n'importe quel thread, renvoyant des copies.
- Les View-Models consultent les données de façon asynchrone (rafraîchissement périodique) ; les observers sont réservés aux traitements synchrones basse fréquence (journalisation), appelés dans le thread émetteur.
- Les listes de canaux de l'IHM sont indépendantes de la source (`getAll...ChannelIds()`), les données du banc n'ayant pas toujours la même source.
- `addTelemetryChannelConstraint` retiré (écriture dans une interface de lecture) ; `severity` sur `uint8_t` (256 niveaux).

## Alternatives écartées
- Observers côté UI : non, les View-Models lisent à leur rythme.

## Conséquences et compromis
- Le chemin haute fréquence (journalisation rapide) passera par une autre voie.
