# ADR-0016 — Découpage en composants CMake

- **Statut :** Acceptée
- **Date :** 2026-11-28

## Contexte
Tout le code de l'application était compilé dans l'exécutable `VelaryonV3` et dans une seule bibliothèque `velaryon_core`, avec `src/` comme unique chemin d'include : n'importe quel fichier pouvait inclure n'importe quel autre, l'architecture n'était que dessinée, et `cmake --graphviz` ne montrait presque rien. Les principes de composants de *Clean Architecture* (REP, CCP, CRP ; ADP, SDP, SAP) et le niveau 3 du modèle C4 demandent des unités aux frontières explicites.

## Décision
- Chaque composant (niveau 3 C4) est une cible CMake distincte `velaryon::<composant>` : bibliothèque `INTERFACE` pour un composant fait seulement d'en-têtes (interfaces), bibliothèque `STATIC` sinon.
- Les dépendances sont déclarées explicitement avec `target_link_libraries` : `PUBLIC` si le type dépendu apparaît dans les en-têtes publics, `PRIVATE` s'il ne sert que dans l'implémentation, `INTERFACE` pour les bibliothèques d'en-têtes.
- Un composant n'expose que son dossier `include/` ; ses en-têtes internes restent dans `src/`.
- Un composant par interface d'entrée partagée (principe CRP) : `view_model_provider_interface`, `logic_widget_interface`, `data_reader_interface`, `plan_widget_interface`, `data_interface`.
- La racine de composition est un exécutable à part (`apps/velaryon`), seul à connaître les implémentations concrètes ; chaque composant concret expose une façade d'assemblage qui reçoit ses dépendances.
- Migration par vagues, du bas du graphe vers le haut ; chaque composant est compilé seul après isolation, puis l'ensemble.
- Garde-fous : vérification des en-têtes publics (`VERIFY_INTERFACE_HEADER_SETS`), contrôle d'absence de cycles et du sens des dépendances, exécutables de démo pour les composants d'IHM. Les composants métier sont testés par une stratégie spécifique (hors démo).
- Composant supprimé : `core::layout` (`PidLayout`, dépendant de Qt et inutilisé).

## Alternatives écartées
- Garder un seul exécutable et une seule bibliothèque : frontières non vérifiées, graphe CMake vide.
- Un composant `ui_interfaces` regroupant toutes les interfaces de l'IHM : un afficheur sans logique dépendrait de `data_reader_interface` (contraire à CRP).
- Modules C++20 : frontière la plus forte, mais support encore fragile avec MinGW, Ninja et `moc`.

## Conséquences et compromis
- Plus de configuration CMake (une cible par composant, dépendances à maintenir).
- L'architecture est imposée par le build : un include ou un appel vers un composant non déclaré ne compile plus.
- `cmake --graphviz` devient le diagramme de composants (C3) généré.
- CMake accepte les cycles entre bibliothèques statiques : leur absence doit être vérifiée à part.
