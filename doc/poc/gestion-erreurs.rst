Une gestion simple des erreurs
================================================================

La question
------------------------------------------------

Une IHM de banc ne doit pas s'arrêter parce qu'un afficheur n'a pas pu être créé ou
qu'un paramétrage a été refusé. Comment signaler une erreur sans exception, sans
code d'erreur à interpréter, et sans remplir les journaux de faux problèmes ?

La réponse du PoC
------------------------------------------------

Deux règles :

- **une erreur est renvoyée dans un** ``core::Result<T, E>`` : soit une valeur, soit
  un message ;
- **une vérification renvoie un** ``bool`` **ou un** ``std::optional`` : « cet
  afficheur est-il paramétrable ? » n'est pas une erreur quand la réponse est non.

Result
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

:api:`Result <velaryon::core::Result>` est inspiré du type du même nom en Rust. Il
contient soit une valeur (``Ok``), soit une erreur (``Err``) ; on teste avant de
lire :

.. literalinclude:: ../../components/core/include/velaryon/core/result.hpp
   :language: cpp
   :caption: core/result.hpp (extrait)
   :start-at: class Result {
   :end-before: // --- Accès avec valeur par défaut

``unwrap()`` sur une erreur lève une exception : c'est une erreur de programmation
(on a oublié de tester), pas une erreur à traiter. Les *tags* ``ok_tag`` et
``err_tag`` lèvent l'ambiguïté quand la valeur et l'erreur sont de types
convertibles l'un en l'autre.

Le type de l'erreur suit la frontière décrite dans :doc:`types-qt-cpp` :
``std::string`` dans ``core`` et les interfaces de données, ``QString`` dans l'IHM.
Les types de retour des interfaces sont toujours concrets.

Renvoyer une erreur
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Chaque couche teste le résultat de la couche du dessous et renvoie sa propre
erreur, sans la masquer :

.. literalinclude:: ../../components/plan_window/src/plan/PlanViewModel.cpp
   :language: cpp
   :caption: plan_window/plan/PlanViewModel.cpp
   :start-at: Result<std::uint64_t, QString> PlanViewModel::addWidget(
   :end-before: void PlanViewModel::removeWidget(

Un message est enrichi quand il remonte d'un niveau où il perdrait son sens :
``applyAll()`` préfixe l'erreur d'une page par le titre de la page
(:doc:`widgets-sans-code-en-dur`), et une page convertit le ``std::string`` de la capacité en
``QString``.

Afficher l'erreur
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Les View-Models ne montrent rien : ils renvoient l'erreur. La vue qui a lancé
l'action la transmet par un signal, et la fenêtre la plus haute l'affiche :

.. literalinclude:: ../../components/plan_window/src/plan/PlanView.cpp
   :language: cpp
   :caption: plan_window/plan/PlanView.cpp
   :start-at: void PlanView::dropEvent(
   :end-before: // -- cadre visible

.. literalinclude:: ../../components/plan_window/src/PlanWindow.cpp
   :language: cpp
   :caption: plan_window/PlanWindow.cpp
   :start-at: void PlanWindow::showError(
   :end-before: } // namespace

.. uml:: sequences/erreur-depot-afficheur.puml
   :caption: Dépôt d'un aperçu : vérification et erreur

Au démarrage, il n'y a pas encore de fenêtre : la racine de composition journalise
l'erreur et continue avec ce qui a pu être construit.

.. literalinclude:: ../../apps/velaryon/main.cpp
   :language: cpp
   :caption: apps/velaryon/main.cpp
   :start-at: velaryon::plan_window::plan::PlanViewModel planViewModel(
   :end-before: QMainWindow window;
   :dedent: 4

Plusieurs erreurs à la fois
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Quand une boucle peut échouer plusieurs fois sans que les autres tours en
dépendent, les messages sont cumulés plutôt que d'arrêter au premier : la façade
d'assemblage de l'afficheur de vanne enregistre toutes les fabriques qu'elle peut,
puis renvoie la liste des échecs (``registerValveControlWidgets``, dans
:doc:`interface-versatile`). À l'inverse, ``applyAll()`` s'arrête à la première
page en échec, parce que les pages suivantes pourraient dépendre de la première.

Les vérifications
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Une vérification n'est pas une erreur, et ne produit ni message ni journal :

.. literalinclude:: ../../components/widget_logic_dialog/src/WidgetLogicDialogViewModel.cpp
   :language: cpp
   :caption: widget_logic_dialog/WidgetLogicDialogViewModel.cpp
   :start-at: bool WidgetLogicDialogViewModel::isEditable(
   :end-before: Result<QList<WidgetLogicDialogViewModel::BasePageViewModel*>, QString>

De même, ``WidgetMimeData::decode()`` renvoie un ``std::optional`` (les données
déposées viennent-elles de la palette ?) et ``isRelevantFor()`` un ``bool`` (la page
s'applique-t-elle à l'afficheur ?).

Compromis
------------------------------------------------

- **Un message texte, pas un type d'erreur** : on ne peut pas réagir différemment
  selon la cause sans comparer des chaînes. Suffisant pour une IHM qui affiche
  l'erreur à l'opérateur ; un futur code réseau voudra sans doute un type d'erreur
  énuméré.
- **Le code est plus long** qu'avec des exceptions : chaque appel est suivi de son
  test. En échange, chaque fonction qui peut échouer le dit dans sa signature.
- **Deux types d'erreur** (``std::string`` et ``QString``) : une conversion à chaque
  passage de la frontière.
- **Rien n'oblige l'appelant à tester** : ``is_ok()`` est ``[[nodiscard]]``, mais
  un ``Result`` ignoré en entier ne produit pas d'avertissement.

Décisions liées : :doc:`../adr/0004-result-pour-les-erreurs-bool-pour-les-verifications`,
:doc:`../adr/0013-build-presets-et-bibliotheque-core`.
