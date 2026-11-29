# ADR-0013 — Build : presets, bibliothèque Core et tests

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Le projet doit compiler sur Windows et macOS, se lancer depuis l'IDE, et isoler le Core de Qt.

## Décision
- `CMakePresets.json` (Windows Qt MinGW, macOS) ; bundle macOS optionnel ; `windeployqt` après build sous Windows.
- `velaryon_core` : bibliothèque statique sans Qt (core, interfaces de données, simulation, interfaces de paramétrage).
- Tests sans Qt exécutés par CTest.

## Alternatives écartées
- Kit Strawberry sans `CMAKE_PREFIX_PATH` : ne trouvait pas Qt.

## Conséquences et compromis
- macOS non testé.
