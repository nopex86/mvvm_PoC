# ADR-0029 — Initialisation par accolades

- **Statut :** Acceptée
- **Date :** 2026-11-29

## Contexte
`constexpr std::chrono::milliseconds kRefreshPeriod(1000 / 30);` a été lu par Doxygen comme la déclaration d'une fonction `kRefreshPeriod` prenant un paramètre `1000 / 30` : c'est l'ambiguïté du C++ entre une variable initialisée par des parenthèses et une déclaration de fonction (*most vexing parse*). Doxygen a documenté la constante comme une fonction, et `sphinxcontrib-doxylink` a refusé de lire cette entrée, ce qui a bloqué la publication du site. Quatre autres constantes (`kEditButtonSize`, `kPanelButtonSize`, `kFallbackSize`, `kBlue`) étaient aussi documentées comme des fonctions. Le code compile, mais les outils qui le lisent sans être un compilateur se trompent.

## Décision
- **Toute initialisation se fait avec des accolades** : variables, constantes, membres (dans la déclaration de la classe et dans la liste d'initialisation du constructeur), objets temporaires construits explicitement.
  ```cpp
  constexpr std::chrono::milliseconds kRefreshPeriod{1000 / 30};
  std::lock_guard<std::mutex> lock{m_mutex};
  Widget::Widget(QWidget* parent) : QWidget{parent}, m_count{0} {}
  ```
- **Exception** : un type qui a un constructeur prenant une `std::initializer_list`, quand les accolades changeraient le sens de l'appel (`std::vector<int>(3, 0)` crée trois zéros, `std::vector<int>{3, 0}` crée deux éléments ; de même `std::string`, `QList`, `QString` avec un nombre et une valeur). On garde alors les parenthèses, avec un commentaire qui le justifie.
- Les accolades interdisent les conversions avec perte (*narrowing*) : une conversion voulue s'écrit explicitement (`static_cast`).
- Règle appliquée au nouveau code et à tout code modifié ; le code existant est migré à part.

## Alternatives écartées
- **Garder les parenthèses et contourner Doxygen** (exclure des fichiers, désactiver le mode strict de Sphinx) : la doc deviendrait incomplète ou laisserait passer de vraies erreurs.
- **Ne corriger que les cas qui gênent Doxygen** : la règle serait floue et le problème reviendrait.
- **`=` partout** (`auto x = T(...)`) : évite aussi l'ambiguïté, mais ne protège pas des conversions avec perte et s'applique mal aux membres et aux listes d'initialisation.

## Conséquences et compromis
- Les outils qui lisent le code sans le compiler (Doxygen, clang-uml dans une moindre mesure) ne confondent plus une variable avec une fonction.
- Les conversions avec perte deviennent des erreurs de compilation : plus sûr, mais du code existant peut demander des `static_cast` lors de la migration.
- Il faut connaître l'exception des types à `std::initializer_list` : c'est le principal piège de cette règle.
- Le code existant mélange les deux styles tant qu'il n'est pas migré.
