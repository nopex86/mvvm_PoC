# ADR-0010 — Simulation du banc d'essai

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Le PoC a besoin de données cohérentes sans banc réel : 5 canaux de télémétrie (PS01-PS05), 5 canaux d'état (SV01-SV04, TEST), buffers circulaires de 20 slots, 2 Hz.

## Décision
- `core::ring_buffer::RingBuffer<T, N>` (std::array, aucune allocation à l'ajout).
- `TestBenchScenario` : comportement pur du temps (séquence de 30 s STANDBY, ARMED, FIRE, SAFING ; pressions réagissant aux vannes), répond par clé de canal.
- Deux émetteurs (`SimulatedTelemetryChannelPresenter`, `SimulatedStateChannelPresenter`), chacun avec son thread (comme un futur thread réseau), `std::shared_mutex`, identifiants croissants, observers notifiés hors verrou.
- La configuration des canaux (source unique « banc simulé ») est décrite dans `main.cpp` ; TEST : STANDBY, ARMED, FIRE, SAFING, ABORT.

## Alternatives écartées
- Simulateurs indépendants (sinusoïdes + aléatoire) : données sans lien entre elles.
- `std::jthread` : non disponible de façon fiable avec libc++ sur macOS ; remplacé par `std::thread` + drapeau + condition_variable.

## Conséquences et compromis
- Les clés (PS01...) doivent correspondre entre `main.cpp` et le scénario (vérifié à l'exécution seulement).
