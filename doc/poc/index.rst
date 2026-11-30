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

Le banc avait déjà un PoC d'IHM, **Vyra**, écrit par un autre développeur de
l'équipe. C'est une IHM Qt : elle reçoit la télémétrie dans un thread dédié et garde
la dernière valeur de chaque canal ; elle dessine le synoptique du banc dans un SVG
dont les éléments interactifs sont repérés par leurs identifiants ; elle est
configurée par des fichiers JSON.

J'en ai fait une review, accompagnée d'une proposition d'architecture : un cœur en
C++ standard (réseau, enregistrement, état du banc) et une IHM Qt organisée en MVVM,
reliés par des interfaces fixes ; des widgets Qt posés sur le fond SVG pour tout ce
qui est interactif ; des erreurs renvoyées dans un type ``Result`` ; des mesures
jamais séparées de leur horodatage.

La réponse acceptait plusieurs points sur le principe, mais en laissait d'autres
ouverts :

- comment garantir une interface versatile, si possible avec un exemple ;
- placer des widgets Qt plutôt que rendre le SVG interactif, n'est-ce pas coder en
  dur ?
- un cœur sans Qt reste à démontrer, notamment pour le passage des types ;
- le principe et l'intérêt du MVVM ne sont pas évidents, et l'approche semble lourde
  pour un projet étudiant : à discuter sur un exemple concret ;
- la gestion des erreurs : d'accord sur le principe, mais à garder simple au départ.

Plutôt que de prolonger la discussion par écrit, j'ai écrit ce PoC : il répond à
chacune de ces questions sur un cas concret, l'afficheur de contrôle de vanne.

Les questions
------------------------------------------------

Le PoC répond, par des exemples tirés de son code, à six questions. Elles sont
rangées pour que chacune s'appuie sur les précédentes : d'abord le MVVM et la
logique d'un afficheur, puis le lien avec le cœur, la versatilité du plan, le
paramétrage par l'opérateur et les erreurs.

- :doc:`mvvm`
- :doc:`logique-widget`
- :doc:`types-qt-cpp`
- :doc:`interface-versatile`
- :doc:`widgets-sans-code-en-dur`
- :doc:`gestion-erreurs`

Ce que le PoC ne couvre pas est décrit dans :doc:`limites`.

.. toctree::
   :maxdepth: 1
   :hidden:

   interface
   mvvm
   logique-widget
   types-qt-cpp
   interface-versatile
   widgets-sans-code-en-dur
   gestion-erreurs
   limites

L'interface est présentée page suivante : :doc:`interface`.
