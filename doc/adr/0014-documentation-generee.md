# ADR-0014 — Documentation générée depuis le code (cible docs)

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Les diagrammes faits main divergent du code sur un gros projet ; on veut des vues toujours à jour.

## Décision
- Cible CMake `docs`, à la demande (hors ALL) : graphe des cibles (`cmake --graphviz`), diagrammes clang-uml (global, un par module, namespaces, includes) convertis en PNG dans `doc-gen/`.
- Le code ajouté par `Q_OBJECT` est retiré des diagrammes par `doc-gen/strip_qt_meta.cmake` (les filtres clang-uml ne s'appliquent pas aux méthodes).

## Alternatives écartées
- Génération à chaque compilation : trop lente (environ 10 min).
- `-DQ_MOC_RUN` pour masquer Q_OBJECT : casse l'analyse.

## Conséquences et compromis
- Les diagrammes générés n'ont ni notes, ni ownership Qt, ni sens des liens.
- Le diagramme global de classes est illisible (trop large) ; le graphe CMake est pauvre tant que les modules ne sont pas des cibles distinctes.
