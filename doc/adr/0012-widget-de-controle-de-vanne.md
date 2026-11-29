# ADR-0012 — Widget de contrôle de vanne

- **Statut :** Acceptée, remplacée en partie par ADR-0018
- **Date :** 2026-11-24

## Contexte
Premier afficheur réel du PoC, distinct d'un futur `ValveWidget`.

## Décision
- Module `features::ui::valve_control_widget` (`ValveControlWidget`, `...ViewModel`, `...Factory`, `...Presentation`, `...ChannelDefaults`).
- Canaux : Amont/Aval (ΔP), Position (titre, état, couleur), commandes Ouvrir/Fermer (le bouton propose l'action contraire), état d'afficheur « Essai » avec « Bloqué (armé) » et « Bloqué (tir) » : commandes bloquées et widget grisé.
- Rafraîchissement par un `QTimer` à 30 Hz injecté dans le View-Model, partagé par tous les afficheurs ; `presentationChanged()` seulement si la présentation change.
- Rendu : une seule bordure épaisse colorée par l'état (pas de double cadre), couleurs neutres par défaut (bleu de la charte), retour visuel du bouton (survol, appui, curseur).
- Deux types préconfigurés dans la palette (SV01, SV02) en attendant la sauvegarde de configuration.

## Alternatives écartées
- Timer créé par la fabrique, rafraîchissement à 4 Hz : refusé.
- Une seule entrée « Vanne » non assignée : remis à plus tard.

## Conséquences et compromis
- Rafraîchissement à 30 Hz pour des données à 2 Hz : la plupart des cycles ne changent rien (coût négligeable).
- Commandes seulement journalisées.
