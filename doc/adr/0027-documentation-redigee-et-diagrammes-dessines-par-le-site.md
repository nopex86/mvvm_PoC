# ADR-0027 — Documentation rédigée, diagrammes dessinés par le site

- **Statut :** Acceptée
- **Date :** 2026-11-29

## Contexte
Le site du projet (ADR-0026) n'avait qu'une page d'accueil. La documentation rédigée (présentation du PoC, architecture, méthode, retour d'expérience) doit y être écrite, avec des diagrammes de séquence faits main. Les images des diagrammes (clang-uml, graphe CMake, C3 fait main) étaient versionnées en PNG : Git garde une copie complète de chaque version d'une image binaire, et une image versionnée peut être en retard sur sa source. Par ailleurs, l'interface du site était passée en anglais alors que tout le contenu est en français.

## Décision
- **Tout en français pour l'instant** : interface des deux sites (`OUTPUT_LANGUAGE`, `language`) et contenu.
- **Formats** : les pages rédigées sont en reStructuredText ; les ADR restent en Markdown, la convention la plus répandue pour les ADR, et sont lus par Sphinx avec `myst-parser`. Leur sommaire dans le site est une page reStructuredText à part ; leur `README.md` reste l'index lisible sur GitHub et n'est pas repris dans le site.
- **Organisation des pages**, dans le dossier de la documentation :
  - l'accueil et quatre parties : le PoC (`poc/`), l'architecture (`architecture/`, avec une page par composant dans `architecture/composants/`), la méthode (`methode/`), les décisions (sommaire des ADR) ;
  - les images qui ne sont pas des diagrammes (croquis, captures d'écran) restent des fichiers PNG versionnés.
- **Seules les sources des diagrammes sont versionnées** (`.puml`, `.dot`) : les diagrammes générés de `doc-gen/` (clang-uml, graphe CMake), le C3 fait main et les diagrammes de séquence. Le site les dessine en SVG à chaque construction, sur la VM GitHub : PlantUML (version fixée, extension `sphinxcontrib-plantuml`) et Graphviz (`sphinx.ext.graphviz`). Les PNG produits en local par la cible `docs` restent utiles à la relecture et sont ignorés par Git.
- **Règle des images** : un diagramme est versionné sous forme de source texte et dessiné en SVG par le site, partout où c'est possible. Le PNG reste le format des images qui ne sont pas des diagrammes, et des diagrammes produits en local.
- **Diagrammes de séquence faits main en PlantUML**, selon les conventions UML : participants `instance : Type` avec stéréotype, regroupés par composant ; appels synchrones, retours (seulement s'ils comptent) et messages asynchrones distingués ; barres d'activation ; fragments `alt` / `opt` ; un scénario par diagramme.
- **Liens vers la référence de l'API** : `sphinxcontrib-doxylink` et le fichier `.tag` de Doxygen (rôle `:api:`).
- **Avertissements Sphinx publiés en annotations** du run GitHub, lisibles sans ouvrir les journaux.

## Alternatives écartées
- **ADR en reStructuredText** : un seul format, mais à contre-courant de la convention des ADR (MADR, adr-tools), et moins bien affiché par GitHub.
- **Images des diagrammes versionnées, générées en local** : l'image peut être en retard sur sa source, et l'historique Git grossit à chaque régénération.
- **Diagrammes en PNG sur le site** : flous au zoom, texte non sélectionnable ; le redimensionnement des SVG, mal géré en Markdown sur GitHub, est assuré par Sphinx (`:width:`, `:scale:`).
- **Diagrammes de séquence en Mermaid** : moins précis que PlantUML pour la notation UML, et un deuxième langage de diagramme.

## Conséquences et compromis
- Les diagrammes ne se voient plus en parcourant le dépôt sur GitHub : il faut aller sur le site, ou les générer en local.
- Le site dépend de Java et de PlantUML sur la VM (une version de plus à tenir à jour) ; la construction prend un peu plus longtemps.
- Le site reflète les sources `.puml` / `.dot` commitées : les diagrammes générés de `doc-gen/` doivent toujours être régénérés en local (cible `docs`) puis commités.
- L'interface du site Doxygen redevient partiellement en anglais (traduction française de Doxygen incomplète, avertissement à chaque génération).
- Deux formats de texte coexistent (reStructuredText et Markdown) : la règle est simple (Markdown pour les ADR seulement), mais il faut connaître les deux.
- Remplace en partie ADR-0020 (PNG versionnés dans `doc-gen/`), ADR-0025 (image du C3 versionnée) et ADR-0026 (interface en anglais).
