#pragma once

#include <memory>

#include <QObject>
#include <QPointer>
#include <QString>

#include "velaryon/core/result.hpp"
#include "velaryon/data_interface/telemetry_data/ITelemetryChannelPresenter.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewModelFactory.hpp"

namespace velaryon::logic_pages::telemetry_channel_page {

/**
 * @brief Fabrique du View-Model de la page « Telemetry Ch ».
 *
 * Pertinente si l'afficheur implémente aussi ITelemetryChannelReader (isRelevantFor() :
 * vérification de condition, pas une erreur).
 */
class TelemetryChannelsPageViewModelFactory final : public velaryon::widget_logic_dialog::page_interface::IPageViewModelFactory {
public:
    using ITelemetryChannelPresenter = velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter;

    /// @param telemetryChannelPresenter Liste des canaux sources, transmise aux View-Models.
    explicit TelemetryChannelsPageViewModelFactory(std::shared_ptr<ITelemetryChannelPresenter> telemetryChannelPresenter);

    bool isRelevantFor(const ILogicWidget& logicWidget) const override;
    velaryon::core::Result<QPointer<velaryon::widget_logic_dialog::page_interface::BasePageViewModel>, QString>
    createViewModel(ILogicWidget& logicWidget, QObject* parent) const override;

private:
    std::shared_ptr<ITelemetryChannelPresenter> m_telemetryChannelPresenter;
};

} // namespace velaryon::logic_pages::telemetry_channel_page
