#pragma once

#include <cstdint>
#include <vector>

#include <QComboBox>
#include <QString>
#include <QVariant>

namespace velaryon::logic_pages::page_components {

/**
 * @brief Entrée d'une liste de choix de canal source (pages télémétrie et états).
 *
 * Texte « clé — libellé » (ex. « PS01 — Pression réservoir LOX ») ;
 * channelId 0 = « non assigné ».
 */
struct SourceChannelOption {
    std::uint64_t channelId = 0;  ///< Canal source (0 = non assigné).
    QString text;                 ///< Texte affiché.
};

/**
 * @brief Remplit une liste déroulante et sélectionne le canal courant.
 * @param combo Liste à remplir (vidée au préalable, signaux bloqués).
 * @param options Entrées, dans l'ordre d'affichage.
 * @param selectedChannelId Canal à sélectionner (première entrée si absent).
 */
inline void fillSourceChannelCombo(QComboBox& combo, const std::vector<SourceChannelOption>& options,
                                   std::uint64_t selectedChannelId)
{
    const bool blocked = combo.blockSignals(true);
    combo.clear();
    for (const SourceChannelOption& option : options) {
        combo.addItem(option.text, QVariant::fromValue<qulonglong>(option.channelId));
        if (option.channelId == selectedChannelId) {
            combo.setCurrentIndex(combo.count() - 1);
        }
    }
    combo.blockSignals(blocked);
}

} // namespace velaryon::logic_pages::page_components
