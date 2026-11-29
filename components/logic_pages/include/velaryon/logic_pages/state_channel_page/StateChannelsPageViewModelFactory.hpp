#pragma once

#include <memory>

#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/state_data/IStateChannelPresenter.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewModelFactory.hpp"

namespace velaryon::logic_pages::state_channel_page {

/**
 * @brief Fabrique du View-Model de la page « State Ch ».
 *
 * Pertinente si l'afficheur implémente aussi IStateChannelReader (isRelevantFor() :
 * vérification de condition, pas une erreur).
 */
class StateChannelsPageViewModelFactory final : public velaryon::widget_logic_dialog::page_interface::IPageViewModelFactory {
public:
    using IStateChannelPresenter = velaryon::data_interface::state_data::IStateChannelPresenter;

    /// @param stateChannelPresenter Canaux et valeurs sources, transmis aux View-Models.
    explicit StateChannelsPageViewModelFactory(std::shared_ptr<IStateChannelPresenter> stateChannelPresenter);

    bool isRelevantFor(const ILogicWidget& logicWidget) const override;
    velaryon::core::Result<QPointer<velaryon::widget_logic_dialog::page_interface::BasePageViewModel>, QString>
    createViewModel(ILogicWidget& logicWidget, QObject* parent) const override;

private:
    std::shared_ptr<IStateChannelPresenter> m_stateChannelPresenter;
};

} // namespace velaryon::logic_pages::state_channel_page
