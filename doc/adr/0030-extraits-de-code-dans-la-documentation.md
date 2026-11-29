# ADR-0030 — Extraits de code dans la documentation

- **Statut :** Acceptée
- **Date :** 2026-11-29

## Contexte
Les pages « Le PoC » répondent aux questions par des extraits du code. Un extrait copié dans la page se périme dès que le code change, sans que rien ne le signale. Il faut des extraits lus dans les sources à chaque construction du site, et une construction qui échoue quand un extrait ne peut plus être trouvé.

## Décision
- Un extrait est inclus avec la directive `literalinclude` de Sphinx, qui relit le fichier source à chaque construction du site.
- **Il est repéré par le texte de lignes existantes** du code, sans marqueur ajouté :
  - `:start-at:` : la première ligne de l'extrait, en général la signature de la fonction ou la déclaration de la classe ;
  - `:end-before:` : la ligne qui suit l'extrait, en général la signature de la fonction suivante, ou `} // namespace` en fin de fichier ;
  - `:end-at:` seulement quand la dernière ligne de l'extrait est unique dans la suite du fichier (un motif est une simple sous-chaîne : `}` correspondrait à la première accolade fermante venue).
  ```rst
  .. literalinclude:: ../../components/plan_window/src/plan/PlanViewModel.cpp
     :language: cpp
     :caption: PlanViewModel.cpp
     :start-at: PlanViewModel::addWidget(
     :end-before: void PlanViewModel::removeWidget(
  ```
- Un motif disparu provoque un avertissement de Sphinx, donc l'échec de la construction en mode strict (`-W`, ADR-0026) : le site n'est pas publié et l'annotation du run nomme la page.
- `:dedent:` retire l'indentation d'un extrait pris au milieu d'une fonction ; `:emphasize-lines:` n'est pas utilisé (les numéros de ligne relatifs se décalent sans prévenir).

## Alternatives écartées
- **Copier le code dans la page** (`code-block`) : rien ne signale qu'il est périmé.
- **Numéros de ligne** (`:lines:`) : décalés au premier ajout dans le fichier, sans avertissement ; l'extrait montre alors un autre code.
- **Marqueurs dans le code** (`// [doc-ajout-afficheur]` avec `:start-after:` / `:end-before:`) : extraits stables, mais le code porte des commentaires qui ne servent qu'au site, et un marqueur déplacé par mégarde n'est pas détecté.
- **Lier vers la référence Doxygen sans extrait** : le lecteur perd le fil de l'explication.

## Conséquences et compromis
- Les extraits sont toujours à jour, et une signature renommée bloque la publication au lieu de laisser une page fausse.
- Une modification **à l'intérieur** d'un extrait n'est pas détectée : l'extrait montre le nouveau code, mais le texte qui l'explique peut ne plus lui correspondre. La relecture des pages reste nécessaire après une modification du code cité.
- Le motif de fin dépend du code qui suit l'extrait : si la fonction suivante est renommée, la construction échoue alors que l'extrait n'a pas changé ; si une fonction est insérée entre les deux, l'extrait l'inclut sans erreur. Le motif de fin est donc choisi aussi proche et stable que possible.
- Renommer une fonction citée demande de mettre à jour la page : c'est voulu.
