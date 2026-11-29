# ADR-0018 — Façades d'assemblage et registre en composant d'interface

- **Statut :** Acceptée
- **Date :** 2026-11-28

## Contexte
Après le découpage en composants (ADR-0016), `apps/velaryon/main.cpp` assemblait encore tout à la main : description du banc simulé (canaux, valeurs), création et démarrage des émetteurs, huit fabriques de pages, fabriques des vannes, et trois afficheurs factices de démonstration. La racine de composition connaissait donc les classes concrètes de chaque composant et une partie de leur fonctionnement.

## Décision
- Chaque composant concret expose une **façade d'assemblage** qui reçoit ses dépendances sans les choisir :
  - `data_simulation` : `BenchConfiguration`, `defaultBenchConfiguration()`, `startSimulatedBench()` (renvoie les émetteurs vus par les interfaces de `data_interface`), `stateValueIdOf()`, identifiants `bench_channel::...` ;
  - `logic_pages` : `createPageFactories()` (les quatre pages, dans l'ordre du dialog) ;
  - `valve_control_widget` : `registerValveControlWidgets()` avec une liste de `ValveControlWidgetPreset`.
- L'accès au registre des afficheurs devient un composant d'interface, **`plan_widget_registry_interface`**, avec deux interfaces séparées :
  - `IPlanWidgetFactoryRegistry` (lecture : palette, plan), sortie de `plan_window` ;
  - `IPlanWidgetFactoryRegistrar` (écriture : `registerFactory`, utilisé par les façades des afficheurs).
  `PlanWidgetFactoryRegistry` (dans `plan_window`) implémente les deux.
- La racine de composition garde uniquement le **câblage** : quels canaux du banc alimentent quelle vanne, la vanne posée au démarrage, la fenêtre.
- Les afficheurs factices (« Widget 1 à 3 ») quittent l'application et rejoignent la démo de `plan_window` (`components/plan_window/demo/`).
- L'application ne propose plus qu'**une vanne, SV01** (vanne LOX principale, pressions PS01 / PS03).

## Alternatives écartées
- `registerValveControlWidgets()` prenant le registre concret : `valve_control_widget` aurait dépendu de `plan_window` (un afficheur dépendrait du conteneur qui l'accueille).
- Façade des vannes renvoyant seulement la liste des fabriques, enregistrées par `main.cpp` : aucun composant de plus, mais l'enregistrement reste à la charge de la racine de composition.
- Ajouter `registerFactory` à l'interface de lecture : la palette et le plan auraient pu modifier le registre (principe de ségrégation des interfaces).
- Garder les afficheurs factices dans l'application, dans un fichier à part : comportement inchangé, mais du code de démo dans l'application.

## Conséquences et compromis
- `main.cpp` passe d'environ 330 à environ 100 lignes et ne dépend plus que de `data_simulation`, `plan_window`, `logic_pages`, `valve_control_widget` (et Qt).
- Un composant de plus (`plan_widget_registry_interface`) ; `valve_control_widget` en dépend publiquement, `plan_window` aussi.
- L'ordre et la liste des pages sont fixés par `logic_pages` et non plus par l'application.
- Les cas « logique sans page » et « pas de logique » ne se testent plus dans l'application mais dans la démo de `plan_window` (étape 5 du découpage) ; d'ici là, `DemoWidgets` est compilé seul (`velaryon_plan_window_demo_widgets`). Depuis ADR-0019, ils sont compilés dans `plan_window_demo`.
- Remplace en partie ADR-0012 : un seul type de vanne préconfiguré (SV01) au lieu de deux (SV01, SV02).
