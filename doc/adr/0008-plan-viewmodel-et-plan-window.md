# ADR-0008 — PlanViewModel, sauvegarde et PlanWindow

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Le plan n'avait pas de View-Model ; la disposition n'était pas modélisée. La classe principale s'appelait MainWindow sans être la fenêtre principale.

## Décision
- `PlanViewModel` est la source de vérité de la disposition (`PlacedWidget` : id, typeId, géométrie ; ordre d'empilement = ordre de la liste ; mode édition ; cadre affiché). `PlanView` ne fait qu'afficher et relayer.
- `IPlanLayoutStore` (load/save) est défini sans implémentation ; la sauvegarde de la configuration des afficheurs fera l'objet d'un autre PoC (via leurs getters/setters).
- `PlanWindow` est un simple `QWidget`, embarquable (onglet, dock) et instanciable plusieurs fois.
- L'overlay est couplé au plan (assumé) ; l'état ouvert/fermé de la palette est conservé hors mode édition.

## Alternatives écartées
- Pas de View-Model de plan : aucune persistance possible.

## Conséquences et compromis
- Rien n'est écrit sur disque pour l'instant (`load()` / `save()` renvoient Err sans support).
