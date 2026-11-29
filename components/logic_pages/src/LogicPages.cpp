#include "velaryon/logic_pages/LogicPages.hpp"

#include <utility>

#include "velaryon/logic_pages/command_channel_page/CommandChannelsPageViewFactory.hpp"
#include "velaryon/logic_pages/command_channel_page/CommandChannelsPageViewModelFactory.hpp"
#include "velaryon/logic_pages/display_state_page/DisplayStatePageViewFactory.hpp"
#include "velaryon/logic_pages/display_state_page/DisplayStatePageViewModelFactory.hpp"
#include "velaryon/logic_pages/state_channel_page/StateChannelsPageViewFactory.hpp"
#include "velaryon/logic_pages/state_channel_page/StateChannelsPageViewModelFactory.hpp"
#include "velaryon/logic_pages/telemetry_channel_page/TelemetryChannelsPageViewFactory.hpp"
#include "velaryon/logic_pages/telemetry_channel_page/TelemetryChannelsPageViewModelFactory.hpp"

namespace velaryon::logic_pages {

PageFactories createPageFactories(
    std::shared_ptr<velaryon::data_interface::state_data::IStateChannelPresenter> statePresenter,
    std::shared_ptr<velaryon::data_interface::telemetry_data::ITelemetryChannelPresenter> telemetryPresenter)
{
    PageFactories factories;
    factories.viewModelFactories = {
        std::make_shared<state_channel_page::StateChannelsPageViewModelFactory>(statePresenter),
        std::make_shared<telemetry_channel_page::TelemetryChannelsPageViewModelFactory>(std::move(telemetryPresenter)),
        std::make_shared<command_channel_page::CommandChannelsPageViewModelFactory>(statePresenter),
        std::make_shared<display_state_page::DisplayStatePageViewModelFactory>(std::move(statePresenter)),
    };
    factories.viewFactories = {
        std::make_shared<state_channel_page::StateChannelsPageViewFactory>(),
        std::make_shared<telemetry_channel_page::TelemetryChannelsPageViewFactory>(),
        std::make_shared<command_channel_page::CommandChannelsPageViewFactory>(),
        std::make_shared<display_state_page::DisplayStatePageViewFactory>(),
    };
    return factories;
}

} // namespace velaryon::logic_pages
