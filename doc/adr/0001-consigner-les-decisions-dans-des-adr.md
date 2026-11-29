# ADR-0001 — Consigner les décisions dans des ADR

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Les décisions d'architecture et leurs compromis étaient dispersés dans les notes des diagrammes PlantUML et dans les échanges avec l'agent IA. Sur un gros projet, ces notes se désynchronisent du code et l'historique des « pourquoi » se perd.

## Décision
Chaque décision d'architecture ou de conception (choix d'API, de structure, de contrainte, compromis accepté) est consignée dans un ADR : un fichier Markdown numéroté `NNNN-titre.md`, rangé avec les autres ADR (Statut, Date, Contexte, Décision, Alternatives écartées, Conséquences et compromis). Un ADR n'est pas réécrit : une décision qui change est remplacée par un nouvel ADR, l'ancien passe au statut « Remplacée par ADR-XXXX ». L'index est le `README.md` du dossier des ADR. Un ADR ne mentionne pas l'emplacement de ce dossier : il est indiqué une seule fois, dans le `README.md` à la racine du projet (ADR-0025).

## Alternatives écartées
- Garder les décisions uniquement dans les notes des diagrammes : se désynchronise, pas d'historique.
- Un document de conception unique : difficile à maintenir et à relire décision par décision.

## Conséquences et compromis
- Les diagrammes restent descriptifs ; les justifications vivent dans les ADR.
- Coût : écrire un court fichier à chaque décision (consigne ajoutée au workflow).
