# ADR-0002 — Conventions des diagrammes PlantUML

- **Statut :** Acceptée, remplacée en partie par ADR-0017 (règle « `src/` = `doc/src/` »)
- **Date :** 2026-11-24

## Contexte
Les diagrammes faits main mélangeaient dépendances, propriété et dépendances vers chaque type Qt/STL, ce qui les rendait illisibles, et les conventions de flèches n'étaient pas respectées.

## Décision
- Chaque `<nom>.puml` ne contient que classes, héritage/réalisation et dépendances ; la propriété (composition, agrégation, parent Qt, pointeurs intelligents, `QPointer`) va dans `<nom>_ownership.puml`, inclus par aucun autre diagramme.
- Les `<nom>.puml` s'incluent jusqu'au graphe racine `doc/src/poc_small_mvvm.puml` ; les sous-modules sont inclus à l'intérieur du package parent.
- Conventions UML : `<|--` héritage, `<|..` réalisation, `-->` association (membre), `..>` dépendance d'usage, `*--` / `o--` réservés à l'ownership.
- Pas de flèches vers les types de framework ou de la bibliothèque standard.

## Alternatives écartées
- Un seul diagramme par module avec tout : illisible.
- Pointillés partout : contraire à UML, ambigu.

## Conséquences et compromis
- Deux fichiers par module à maintenir.
- Limite constatée : sur un gros projet, ces diagrammes faits main divergent du code (voir ADR-0015).
