La démarche : retour d'expérience
================================================================

Cette page raconte comment le PoC a été construit, erreurs comprises. Elle suit
l'ordre réel du travail, qui n'est pas celui que je suivrais aujourd'hui
(:doc:`c4`).

De la réponse aux questions
------------------------------------------------

Tout part de la réponse à ma review du PoC Vyra (:doc:`../poc/index`). Je l'ai lue
plusieurs fois, en changeant d'objectif à chaque lecture :

#. une première lecture, simplement pour la comprendre ;
#. une deuxième, tablette graphique en main, en annotant le texte avec ce qui me
   traversait l'esprit ;
#. une troisième pour repérer les points qui méritaient une démonstration plutôt
   qu'une discussion ;
#. une quatrième pour formuler ces points en questions auxquelles un PoC pourrait
   répondre.

J'ai ensuite listé les briques techniques que ce PoC devait contenir pour répondre
(des interfaces entre le code Qt et le C++ pur, une gestion des erreurs, un
découpage MVVM complet), puis ce que je pouvais réutiliser de mes projets
précédents : des éléments d'interface graphique, un *logger*, la classe ``Result``.

Une architecture dessinée trop tôt
------------------------------------------------

J'ai très vite commencé à dessiner l'architecture en PlantUML, sous forme d'une
arborescence de diagrammes qui s'incluaient les uns les autres : une vue
d'ensemble en haut, et la possibilité de descendre vers un diagramme plus précis
pour chaque élément. Je ne connaissais pas encore la notion de composant ; j'ai
donc fait évoluer cette arborescence au fil de l'eau, en descendant de plus en plus
dans le détail.

Deux nouveautés pour moi à ce stade :

- **les namespaces**, utilisés pour la première fois, qui ont rendu lisible un
  diagramme devenu énorme ;
- **des notes dans les diagrammes**, pour communiquer l'intention de chaque
  élément.

Et une erreur que je n'ai comprise que plus tard : définir les dépendances sur
l'interface publique d'une classe ne limite en rien les dépendances de son
implémentation. Un diagramme de classes peut être propre pendant que le code
dépend de tout.

Travailler avec l'IA
------------------------------------------------

Pendant cette période, j'ai souvent demandé conseil à l'IA en lui donnant les
sources ``.puml`` de mes diagrammes plutôt que leurs images : du texte, sans
ambiguïté, plutôt qu'une reconnaissance d'image.

Je lui ai ensuite demandé d'implémenter les éléments les plus bas de l'arbre de
dépendances, comme les interfaces de données. C'est là que je me suis rendu compte
que mes idées n'étaient pas encore claires : j'ai fait générer du code plusieurs
fois, pour le supprimer ensuite. Le code généré a servi de révélateur : il montrait
vite ce que la conception ne disait pas.

Repartir de l'interface
------------------------------------------------

Pour retrouver une vision d'ensemble, j'ai dessiné l'interface à la tablette et fait
générer par l'IA une maquette en Python à partir de ces croquis
(:doc:`maquette`). J'ai ensuite découpé cette maquette en éléments logiques, et fait
correspondre l'architecture à ce découpage.

Avec plus d'expérience du *backend* que de la conception d'interfaces, j'ai perdu
beaucoup de temps à chercher la logique métier en partant du *backend*. Elle se
déduisait bien plus facilement des croquis et de la maquette : ce que l'opérateur
voit et fait dit ce dont l'IHM a besoin.

L'implémentation
------------------------------------------------

Une fois le découpage fait et les responsabilités attribuées, l'implémentation
finale a suivi l'arbre de dépendances de bas en haut : d'abord les éléments dont
tout le monde dépend. En chemin, j'ai trouvé de nombreuses incohérences dans mes
diagrammes, et j'ai dû les tenir à jour en parallèle du code pour qu'ils restent
fidèles. C'est un travail sans fin : chaque modification du code est à reporter à
la main.

La documentation, et la découverte des composants
----------------------------------------------------------------

Pour la documentation, je pensais d'abord demander à l'IA de garder les diagrammes
fidèles au code. En me renseignant, j'ai vu que les professionnels utilisent des
outils qui le font sans IA, et mieux : clang-uml pour les diagrammes de classes,
CMake et Graphviz pour le graphe des cibles (:doc:`outils`).

Les premiers diagrammes générés m'ont montré ce qui manquait à ma conception : **les
composants**. Je n'en avais jamais utilisé, et je les confondais avec des fichiers
regroupant plusieurs classes. En me renseignant, j'ai fait le lien avec
*Clean Architecture* de Robert C. Martin, que j'avais lu sans avoir encore le
niveau pour en comprendre de nombreux passages. Une architecture définie à partir
des composants, avec les bons outils, permet de contrôler les dépendances, **y
compris celles des implémentations** : exactement ce qui manquait à mes
diagrammes.

J'ai donc réorganisé le code en composants, en partant des namespaces existants.
Chaque étape de cette réorganisation a été discutée et consignée dans un ADR
(:doc:`../decisions`, à partir de l'ADR-0016).

Ce que je retiens
------------------------------------------------

- **Partir de l'interface** : les croquis et la maquette disent ce que l'IHM doit
  faire ; la logique métier s'en déduit.
- **Penser en composants avant de penser en classes** : c'est le niveau où les
  dépendances se contrôlent, et où l'architecture se vérifie à la compilation.
- **Ne pas maintenir à la main un diagramme que le code peut produire** : seuls les
  diagrammes qui disent une intention (C3, séquences) restent faits main.
- **Consigner les décisions au fil de l'eau** : les ADR racontent pourquoi le code
  est ce qu'il est, et ont rendu cette page possible.
- **Utiliser l'IA sur une conception claire** : sur une idée floue, elle produit du
  code à jeter ; sur une conception écrite, elle va vite, et les outils vérifient
  ce qu'elle écrit.

J'en ai tiré une méthode pour les prochains projets, décrite dans :doc:`c4`.
