Le PoC
================================================

Velaryon est une preuve de concept (*proof of concept*, PoC) de l'IHM opérateur
d'un banc d'essai de moteur-fusée à ergols liquides. L'opérateur y compose un
**plan** : il pose des **afficheurs** (ici, des afficheurs de contrôle de vanne), les
déplace, les redimensionne, et paramètre pour chacun les canaux de données qu'il
affiche et les commandes qu'il envoie. Les données viennent d'un **banc simulé**, qui
joue une séquence d'essai complète.

Le PoC est écrit en C++20 avec Qt 6, selon le patron MVVM (*Model-View-ViewModel*),
et découpé en composants CMake (voir :doc:`../architecture/index`).

Origine
------------------------------------------------

Ce PoC fait suite à la review d'un PoC précédent, Vyra. La réponse à mon rapport de
review soulevait des points qui méritaient une démonstration plutôt qu'une
discussion. Après plusieurs relectures, je les ai reformulés en questions, et j'ai
déterminé les briques techniques qu'un nouveau PoC devait contenir pour y répondre :
des interfaces entre le code Qt et le code C++ pur, une gestion des erreurs, un
découpage MVVM complet sur un cas concret.

.. note:: À compléter : ce qu'était le PoC Vyra et les points précis de la réponse à
   la review.

Les questions
------------------------------------------------

Le PoC répond, par des exemples tirés de son code, à cinq questions :

- :doc:`interface-versatile`
- :doc:`logique-widget`
- :doc:`types-qt-cpp`
- :doc:`mvvm`
- :doc:`gestion-erreurs`

Ce que le PoC ne couvre pas est décrit dans :doc:`limites`.

.. toctree::
   :maxdepth: 1
   :hidden:

   interface
   interface-versatile
   logique-widget
   types-qt-cpp
   mvvm
   gestion-erreurs
   limites

L'interface est présentée page suivante : :doc:`interface`.
