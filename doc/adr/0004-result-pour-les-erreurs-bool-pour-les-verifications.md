# ADR-0004 — core::Result pour les erreurs, bool pour les vérifications

- **Statut :** Acceptée
- **Date :** 2026-11-24

## Contexte
Le Core fournit `core::Result<T, E>`. Il fallait distinguer une erreur d'une simple vérification de condition, pour ne pas polluer les journaux.

## Décision
- Toute erreur est signalée par `core::Result` (`std::string` côté Core et interfaces de données, `QString` côté UI) ; les types de retour des interfaces sont toujours concrets.
- Une vérification (« ce widget est-il éditable ? », « ces données viennent-elles de la palette ? ») renvoie un `bool` ou un `std::optional`.

## Alternatives écartées
- `Result<QString, QString>` : interdit par le `static_assert` de `Result` (T et E doivent différer).

## Conséquences et compromis
- Exemple : `WidgetMimeData::decode()` renvoie `std::optional<QString>`.
