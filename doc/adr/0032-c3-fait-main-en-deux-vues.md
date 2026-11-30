# ADR-0032 — C3 fait main en deux vues, avec légende

- **Statut :** Acceptée
- **Date :** 2026-11-30

## Contexte
Depuis l'ADR-0031, le C3 fait main montre toutes les dépendances déclarées : 32 flèches. Dans un seul diagramme, les flèches vers `core` (9) et vers `view_model_provider_interface` (4) traversent tout le dessin, et la mise en page de PlantUML (Graphviz) ne peut pas placer ces composants utilisés de partout sans croiser les autres flèches. Par ailleurs, le diagramme n'expliquait ses styles de flèches et ses couleurs que dans des commentaires du source, invisibles sur le site, alors que le graphe CMake a une légende.

## Décision
- **Le C3 fait main est dessiné en deux vues**, qui partagent un même fichier de composants :
  - `doc/architecture/c3_composants.iuml` : partie commune, incluse par les deux vues (`!include`) et jamais dessinée seule : composants, regroupement frontend / backend, couleurs, règles de synchronisation ;
  - `c3_legende.iuml` : la légende, dans son propre fichier inclus par `c3_composants.iuml`. Elle ne décrit aucun composant du projet et ne change pas quand l'architecture change : séparée, elle ne se mélange pas aux composants à synchroniser, et pourra servir à d'autres diagrammes faits main ;
  - `c3_dependances.puml` (vue 1/2) : l'application et les dépendances des composants entre eux ;
  - `c3_transverses.puml` (vue 2/2) : les dépendances vers les deux composants utilisés de partout, `view_model_provider_interface` et `core`.
- **Chaque dépendance déclarée figure dans exactement une des deux vues** : à elles deux, elles ont les mêmes flèches que `doc-gen/cmake/targets.dot` (ADR-0031). Chaque vue porte la date de synchronisation.
- **Légende dessinée**, sur le modèle de celle du graphe CMake : un exemple de chaque type de composant et de chaque style de flèche (privée, publique, `INTERFACE`).
- **Couleurs** : violet (`#E1BEE7`) pour un composant d'en-têtes, bleu (`#BBDEFB`) pour un exécutable, gris par défaut pour un composant compilé.
- Le fichier commun a l'extension `.iuml` (convention PlantUML pour un fichier inclus) : le site ne dessine que les `.puml` cités par une page.
- Remplace le nom `c3_components.puml` de l'ADR-0025 (le principe de synchronisation reste valable).

## Alternatives écartées
- **Un seul diagramme** : complet d'un coup d'œil, mais illisible avec 32 flèches.
- **Retirer les flèches vers `core`** et le dire dans une note : contraire à l'ADR-0031, le C3 ne correspondrait plus au graphe généré.
- **Dupliquer les composants dans chaque vue** : deux listes à tenir identiques à la main ; le fichier inclus n'en garde qu'une.
- **Légende en texte** (bloc `legend` de PlantUML) : ne peut pas montrer les styles de flèches eux-mêmes.

## Conséquences et compromis
- Chaque vue est lisible, mais aucune ne montre toutes les dépendances d'un composant : pour `plan_window`, il faut lire les deux.
- La comparaison avec le C3 généré se fait sur les deux vues réunies.
- Un composant ajouté se déclare une fois, dans `c3_composants.iuml` ; ses dépendances vont dans l'une ou l'autre vue.
- La légende occupe une colonne de chaque vue.
- Le site doit résoudre l'`!include` relativement au dossier du diagramme : vérifié par la construction du site sur GitHub.
