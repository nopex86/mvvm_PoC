# ADR-0011 — Interfaces de paramétrage des afficheurs (data_reader_interface)

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Les afficheurs exposent leur configuration aux pages de la fenêtre de logique.

## Décision
- Namespaces `features::ui::data_reader_interface::{state_data_reader, telemetry_data_reader}` ; C++ standard ; utilisées dans le thread UI uniquement.
- Les getters renvoient la liste fixée par l'afficheur ; un setter met à jour l'entrée de même clé et renvoie Err si elle n'existe pas (aucune création).
- `IStateChannelReader` regroupe canaux et couleurs (inséparables en IHM industrielle).
- `IStateDisplay` : paires get/set pour canaux et états ; `DisplayStateValueParameters.displayChannelId` rattache un état à un canal de l'afficheur ; l'ordre des états n'a plus d'importance.

## Alternatives écartées
- Séparer les couleurs dans une autre interface : refusé.
- Ranger tous les états sous chaque canal sans `displayChannelId` : faux dès deux canaux.

## Conséquences et compromis
- L'envoi réel d'une commande au banc n'est pas couvert (chantier côté data_interface).
