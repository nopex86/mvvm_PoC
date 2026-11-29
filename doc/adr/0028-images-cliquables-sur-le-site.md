# ADR-0028 — Images cliquables sur le site

- **Statut :** Acceptée
- **Date :** 2026-11-29

## Contexte
Les diagrammes dessinés par le site (ADR-0027) sont réduits à la largeur de la colonne. Les grands diagrammes de clang-uml (près de 4 700 px de large pour `plan_window`) deviennent illisibles, et rien ne permet de les ouvrir en pleine taille. Les extensions `sphinxcontrib-plantuml` (format `svg_img`) et `sphinx.ext.graphviz` (format `svg`) n'ont pas d'option pour entourer l'image d'un lien.

## Décision
- Toutes les images des pages rédigées (diagrammes PlantUML et Graphviz, captures d'écran, croquis) sont cliquables : un clic ouvre l'image en pleine taille dans un nouvel onglet, où le SVG se zoome sans perte.
- Mis en œuvre par un fichier JavaScript et un fichier CSS du site (`_static/images-cliquables.js` et `.css`, déclarés dans `conf.py`) : le script entoure chaque image d'un lien vers elle-même ; le CSS laisse passer le clic à travers l'`<object>` qui contient le graphe Graphviz.

## Alternatives écartées
- **Format `svg_obj` / `svg` des extensions** : l'image reste dans un `<object>`, non cliquable, sans lien vers la pleine taille.
- **Une directive `image` écrite à la main pour chaque diagramme, avec `:target:`** : demande de générer les SVG hors de Sphinx, ce qui revient aux images versionnées écartées par ADR-0027.
- **Extension de type « lightbox »** : ne s'applique qu'à ses propres directives, pas aux images produites par PlantUML et Graphviz ; une dépendance de plus.

## Conséquences et compromis
- Deux petits fichiers de code (une quinzaine de lignes) à maintenir dans le site ; ils dépendent de la structure HTML du thème furo (les images sont dans `<article>`) : à vérifier en cas de changement de thème.
- Sans JavaScript, les images restent visibles mais ne sont plus cliquables.
- Le lien entoure aussi les captures d'écran et les croquis, ce qui est voulu.
