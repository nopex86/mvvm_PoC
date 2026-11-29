# ADR-0015 — Workflow de documentation visé

- **Statut :** Proposée
- **Date :** 2026-11-24

## Contexte
Le workflow « diagrammes PlantUML parallèles au code » a des limites sur un gros projet (désynchronisation).

## Décision
Orientation, à confirmer dans un prochain PoC :
- à la main, et petit : vues C4 niveaux 1 à 3, un diagramme d'ownership par module, quelques diagrammes de séquence, et les ADR ;
- le code comme source de vérité pour les contrats : interfaces (headers + Doxygen) écrites et revues d'abord ;
- généré : diagrammes de classes par module (clang-uml), namespaces, et graphe des cibles une fois les modules découpés en bibliothèques CMake.

## Alternatives écartées
- Continuer à maintenir tous les diagrammes de classes à la main.

## Conséquences et compromis
- Découper les modules en cibles CMake : plus de configuration, mais architecture imposée par le build.
- À tester : annotations clang-uml dans les commentaires pour garder les notes dans le code.
