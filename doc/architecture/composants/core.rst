core
================================================================

Fondations en C++ standard : ``Result`` et buffer circulaire.

Rôle
------------------------------------------------

Le seul composant dont presque tous les autres dépendent. Il ne contient que du
C++ standard, sans Qt, et aucune logique propre au banc : il pourrait servir à un
autre projet tel quel.

Contenu
------------------------------------------------

- :api:`Result <velaryon::core::Result>` : une valeur ou une erreur, inspiré du type du même nom en Rust (voir :doc:`../../poc/gestion-erreurs`) ;
- :api:`RingBuffer <velaryon::core::ring_buffer::RingBuffer>` : buffer circulaire de capacité fixe, choisie à la compilation ; le plus ancien élément est écrasé quand il est plein. Le banc simulé y garde les derniers échantillons de chaque canal.

Dépendances
------------------------------------------------

- **Dépend de** : aucun composant (bibliothèque standard seulement).
- **Utilisé par** : presque tous les composants.
- **Tests et démo** : tests de ``Result`` et de ``RingBuffer`` (``components/core/tests``).

Décisions liées : :doc:`../../adr/0004-result-pour-les-erreurs-bool-pour-les-verifications`, :doc:`../../adr/0013-build-presets-et-bibliotheque-core`.

Classes
------------------------------------------------

.. uml:: ../../../doc-gen/clang-uml/core.puml
