#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <QComboBox>
#include <QObject>
#include <QString>
#include <QVariant>

#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"

namespace velaryon::logic_pages::page_components {

/**
 * @brief Entrée d'une liste de choix de valeur d'état (pages commandes et états
 * d'afficheur) ; stateValueId 0 = « non assigné ».
 */
struct StateValueOption {
    std::uint64_t stateValueId = 0;  ///< Valeur d'état (0 = non assigné).
    QString text;                    ///< Texte affiché.
};

/**
 * @brief Valeurs d'un canal d'état source, précédées de « non assigné ».
 * @param presenter Accès aux états (peut être nul : liste réduite à « non assigné »).
 * @param sourceChannelId Canal source (0 = aucun : liste réduite à « non assigné »).
 */
inline std::vector<StateValueOption>
stateValueOptions(const velaryon::data_interface::state_data::IStateChannelPresenter* presenter, std::uint64_t sourceChannelId)
{
    std::vector<StateValueOption> options{{0, QObject::tr("— non assigné —")}};
    if (presenter == nullptr || sourceChannelId == 0) {
        return options;
    }
    core::Result<std::vector<std::uint64_t>, std::string> valueIds{presenter->getStateValueIds(sourceChannelId)};
    if (valueIds.is_err()) {
        return options;
    }
    for (const std::uint64_t valueId : valueIds.unwrap()) {
        core::Result<data_interface::state_data::StateValue, std::string> value{presenter->getStateValue(valueId)};
        options.push_back({valueId, value.is_ok() ? QString::fromStdString(value.unwrap().label)
                                                  : QString::number(valueId)});
    }
    return options;
}

/**
 * @brief Remplit une liste déroulante et sélectionne la valeur courante.
 * @param combo Liste à remplir (vidée au préalable, signaux bloqués).
 * @param options Entrées, dans l'ordre d'affichage.
 * @param selectedStateValueId Valeur à sélectionner (première entrée si absente).
 */
inline void fillStateValueCombo(QComboBox& combo, const std::vector<StateValueOption>& options,
                                std::uint64_t selectedStateValueId)
{
    const bool blocked = combo.blockSignals(true);
    combo.clear();
    for (const StateValueOption& option : options) {
        combo.addItem(option.text, QVariant::fromValue<qulonglong>(option.stateValueId));
        if (option.stateValueId == selectedStateValueId) {
            combo.setCurrentIndex(combo.count() - 1);
        }
    }
    combo.blockSignals(blocked);
}

} // namespace velaryon::logic_pages::page_components
