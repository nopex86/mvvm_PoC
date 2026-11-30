# ADR-0033 — Types explicites plutôt qu'`auto`

- **Statut :** Acceptée
- **Date :** 2026-11-30

## Contexte
À la relecture, le code comptait 270 `auto`. Environ 125 recevaient le résultat d'un appel de fonction (`auto colors = channelReader->getStateValueParameters();`) et 59 servaient de type d'élément dans une boucle `for` : le lecteur ne voit ni si la valeur est un `Result` à vérifier, ni ce que contient la liste parcourue, sans ouvrir la déclaration de la fonction. Les indications de type de l'éditeur (clangd) n'aident pas dans un diff, sur GitHub ni dans les extraits de code du site. La lisibilité du code par une autre personne est un objectif du PoC : c'était déjà une remarque de mes revues précédentes.

Les références divergent : Herb Sutter (« *Almost Always Auto* ») et Scott Meyers recommandent un `auto` large ; les guides de style des grands projets le limitent aux cas où le type est évident (C++ Core Guidelines ES.11, Google, LLVM, Qt). Le projet utilise Qt.

## Décision
- **Le type est écrit**, sauf dans les cas des conventions de Qt et de LLVM :
  - **le langage impose `auto`** : variable qui reçoit une lambda, paramètre d'une lambda générique, liaison structurée (`auto [id, item]`), type de retour qui dépend d'un paramètre de template (`core::Result::map`, `and_then`…) ;
  - **le type est déjà écrit sur la ligne** : `std::make_unique<T>`, `std::make_shared<T>`, `new T`, `static_cast<T>`, `dynamic_cast<T*>`, `qobject_cast<T*>` ;
  - **les itérateurs** (`const auto it = m_items.find(id);`).
- **Plus strict que Qt : les boucles `for` écrivent le type de l'élément** (`for (const StateValue& value : m_values)`).
- Un nom de type long est raccourci par une déclaration `using` en tête du `.cpp` ou un alias déjà défini dans la classe, jamais dans un en-tête public.
- Les lignes modifiées suivent l'ADR-0029 : `Result<bool, QString> applied{page->apply()};`.
- Le code existant a été migré en une fois : il reste 103 `auto`, tous dans les cas permis.

## Alternatives écartées
- **« `auto` si le type est évident »** : c'était l'esprit du code existant, et le résultat a été 270 `auto` ; « évident » se rediscute à chaque relecture.
- **Suivre Qt à la lettre** (`auto` permis dans les boucles) : laisse caché le type des éléments dans 59 boucles, là où il aide le plus à lire.
- **« *Almost Always Auto* »** : protège des conversions involontaires, mais l'ADR-0029 (accolades, qui interdisent les conversions avec perte) couvre déjà ce risque.
- **Compter sur les indications de type de l'éditeur** : absentes des diffs, de GitHub et du site.

## Conséquences et compromis
- Les déclarations sont plus longues, surtout avec `Result<std::vector<…>, std::string>` ; quelques lignes sont coupées en deux.
- Changer le type de retour d'une fonction oblige à modifier les variables qui le reçoivent. C'est voulu : le changement devient visible dans le diff.
- Aucun outil ne vérifie la règle (clang-tidy sait remplacer un type par `auto`, pas l'inverse) : elle se vérifie à la relecture, et figure dans les consignes de programmation données à l'assistant.
