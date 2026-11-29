# ADR-0026 — Site du projet : Sphinx et Doxygen liés, générés sur GitHub

- **Statut :** Acceptée, remplacée en partie par ADR-0027
- **Date :** 2026-11-29

## Contexte
Le projet veut un site public : une documentation rédigée (présentation du PoC, des composants et de la méthode, ADR) et une référence de l'API avec les graphes de Doxygen (inclusions, héritage, collaboration, appels à la demande, Mermaid dans les commentaires). Ces graphes complètent les diagrammes de clang-uml (structure et ownership par composant), ils ne les remplacent pas. Rien ne doit être installé pour cela sur le poste de développement, et le dépôt est public.

## Décision
- **Deux sites liés, publiés ensemble** sur GitHub Pages :
  - à la racine, le site Sphinx (source : le dossier `doc/`, configuration `conf.py`) ;
  - dans `/api/`, le site HTML complet de Doxygen (configuration `Doxyfile`, page d'accueil `api-mainpage.md`), copié dans le site Sphinx par `html_extra_path`.
  - L'accueil de chaque site renvoie vers l'autre. Doxygen produit aussi un fichier `.tag`, qui servira à lier les noms de classe des pages Sphinx aux pages Doxygen (`sphinxcontrib-doxylink`) quand la doc sera rédigée.
- **Génération sur une VM GitHub** (workflow `.github/workflows/docs.yml`) à chaque push sur `main` qui touche le code ou la doc : Graphviz, Doxygen en version fixée (1.17.0, celle d'Ubuntu ne gère pas Mermaid), Python et les paquets de `requirements.txt` en versions fixées. Les tâches longues (clang-uml, Qt) restent sur le poste : le site reprend les diagrammes versionnés dans `doc-gen/`.
- **Doxygen sans CMake** : un `Doxyfile` versionné, avec seulement les réglages différents des valeurs par défaut, lancé depuis la racine. Configurer le projet CMake sur la VM demanderait d'y installer Qt.
- **Doxygen extrait tout** (`EXTRACT_ALL`, membres privés, code source navigable) pour que les graphes et la navigation soient complets.
- **Graphes Doxygen en SVG interactif** (zoom, déplacement, nœuds cliquables), **graphes de classes au style UML** (`UML_LOOK`, `DOT_UML_DETAILS` : attributs et méthodes avec types et paramètres, 10 membres au plus par classe). Graphes d'appels désactivés globalement, à la demande avec `\callgraph` / `\callergraph`. Mermaid dessiné par le navigateur (`MERMAID_RENDER_MODE = CLIENT_SIDE`).
- **Périmètre de la règle « images en PNG »** : elle vise les diagrammes versionnés et inclus dans un `.md` ou un `.rst` (C3 fait main, `doc-gen/`), pour faciliter leur intégration. Elle ne s'applique pas aux images que Doxygen produit pour son site, ni aux diagrammes Mermaid dessinés par le navigateur.
- **Pour l'instant, le site Sphinx n'a qu'une page d'accueil** ; les ADR et le C3 fait main sont exclus (`exclude_patterns`) jusqu'à la documentation complète. Il faudra alors choisir quels dossiers contiennent du reStructuredText et lesquels du Markdown (myst-parser).

## Alternatives écartées
- **Breathe** (API de Doxygen affichée dans Sphinx) : pas de pages automatiques (index, fichiers), graphes d'appels et Mermaid des commentaires non repris ; la même API aurait deux rendus.
- **Exhale** (pages d'API générées pour Breathe) : lent, fragile, et ses pages ne peuvent pas accueillir les diagrammes et la présentation des composants.
- **Générer le site par CMake** (`doxygen_add_docs`, cible `site`) : demanderait Qt sur la VM, plusieurs minutes à chaque push.
- **Régénérer les diagrammes clang-uml sur la VM** : demande Qt et une base de compilation ; plus de 10 minutes par push.
- **Graphes Doxygen en PNG** : pas de zoom ni de déplacement dans les grands graphes.
- **Interface en français** : la traduction française de Doxygen n'est plus à jour depuis la 1.9.5, des phrases restaient en anglais.
- **Graphes de classes au style Doxygen par défaut** (boîtes avec le seul nom de la classe) : ne montrent pas les membres.

## Conséquences et compromis
- Sans installation locale de Sphinx, le résultat ne se voit qu'après un push ; les erreurs apparaissent dans les journaux du workflow (`sphinx-build -W` fait échouer la publication sur un avertissement). Doxygen, déjà installé, peut se lancer en local (`doxygen doc/Doxyfile`, environ 25 s).
- Le site montre les diagrammes clang-uml tels qu'ils sont commités : oublier de régénérer `doc-gen/` se voit publiquement.
- Trois fichiers de configuration à entretenir (`Doxyfile`, `conf.py`, workflow) et des versions à tenir à jour (Doxygen, paquets Python, actions GitHub).
- `EXTRACT_ALL` fait taire les avertissements sur les API non documentées : la règle « documenter les API publiques » reste vérifiée à la relecture.
- Les graphes d'appels de Doxygen viennent de son propre analyseur, pas d'un compilateur : ils peuvent manquer des appels (templates, lambdas, signaux et slots de Qt).
- Le style UML agrandit les graphes, surtout ceux de collaboration (chaque classe liée est détaillée), et recoupe en partie les diagrammes de clang-uml.
- Mermaid demande Internet pour être affiché (CDN) ; le zoom des SVG interactifs repose sur le JavaScript du site.
- Les noms de classe sont affichés sans leur namespace (`HIDE_SCOPE_NAMES`), sur les pages comme dans les graphes : deux classes de même nom dans des namespaces différents (par exemple `core::Result` et un `Result` de `logic_pages`) ne se distinguent plus qu'en suivant le lien ou dans l'arborescence.
- L'interface des deux sites est en anglais (`OUTPUT_LANGUAGE`, `language`) ; les commentaires Doxygen du code restent en français tant qu'ils ne sont pas traduits, d'où un site mixte.
- GitHub Pages et les minutes de GitHub Actions sont gratuits pour un dépôt public ; un dépôt privé demanderait un abonnement payant.
