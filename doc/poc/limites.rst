Limites du PoC
================================================

Le PoC répond à des questions d'architecture ; il n'est pas une IHM de banc prête à
l'emploi. Voici ce qu'il ne couvre pas.

Le temps des mesures
------------------------------------------------

Le PoC ne gère pas l'horodatage des valeurs.

- **Pas de T0.** Sur le banc réel, le T0 (le moment où l'essai a vraiment commencé)
  est donné par la carte d'acquisition, et il est relatif à son horloge
  interne. Cette horloge doit être recalée sur celle de l'IHM à l'établissement de la
  connexion. Rien de tout cela n'existe dans le PoC : le banc simulé vit dans le même
  processus que l'IHM, sur la même horloge.
- **Pas de péremption des valeurs.** Un afficheur montre la dernière valeur reçue,
  quel que soit son âge : si un canal cesse d'émettre, rien ne signale à l'opérateur
  que la valeur affichée n'est plus à jour.

Les réglages d'exécution
------------------------------------------------

Il manque un système de **variables globales d'exécution** : des réglages partagés
par toute l'application et modifiables pendant qu'elle tourne (et non des variables
globales au sens du code). Le délai de péremption des valeurs en serait un (de
l'ordre de 3 s, réglable).

La sauvegarde
------------------------------------------------

Ni la disposition du plan, ni le paramétrage des afficheurs ne sont sauvegardés : à
chaque lancement, le plan repart vide. L'interface de sauvegarde de la disposition
est définie mais pas implémentée ; la sauvegarde du paramétrage des afficheurs fera
l'objet d'un autre PoC (:doc:`../adr/0008-plan-viewmodel-et-plan-window`). En
attendant, la palette propose des afficheurs déjà paramétrés
(:doc:`../adr/0012-widget-de-controle-de-vanne`).

Les afficheurs
------------------------------------------------

- **Un seul type d'afficheur**, le contrôle de vanne : il suffit à démontrer les
  mécanismes (pose sur le plan, paramétrage par pages, commandes bloquées pendant
  l'essai).
- **Pas de graphiques** : aucune courbe ne trace l'évolution d'une mesure dans le
  temps.

Le banc
------------------------------------------------

Le banc est simulé (:doc:`../adr/0010-simulation-du-banc`) : la communication réseau
avec un banc réel n'est pas écrite. Les émetteurs simulés tournent chacun dans leur
propre thread, comme le ferait un futur thread réseau, pour que l'IHM soit déjà
confrontée à des données arrivant de façon asynchrone.

Le format des trames et leur décodage relèvent du cœur de l'application, écrit en
C++ standard, et sont hors du périmètre de ce PoC centré sur l'IHM. Une démo
spécifique de l'interface avec le banc (le contrat d'interface, ou ICD) pourrait
suivre.
