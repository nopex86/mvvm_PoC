#include "velaryon/data_simulation/SimulatedStateChannelPresenter.hpp"

#include <utility>

namespace velaryon::data_simulation {

using velaryon::core::Result;

namespace {

const std::string kUnknownChannel = "Canal d'état inconnu.";

} // namespace

SimulatedStateChannelPresenter::SimulatedStateChannelPresenter(std::vector<StateChannel> channels,
                                                               std::vector<StateValue> values,
                                                               Sampler sampler,
                                                               std::chrono::milliseconds period,
                                                               std::chrono::steady_clock::time_point epoch)
    : m_channels(std::move(channels))
    , m_values(std::move(values))
    , m_sampler(std::move(sampler))
    , m_period(period)
    , m_epoch(epoch)
    , m_rings(m_channels.size())  // emplacements alloués une fois pour toutes
{
}

SimulatedStateChannelPresenter::~SimulatedStateChannelPresenter()
{
    stop();
}

// -- thread émetteur --------------------------------------------------------

void SimulatedStateChannelPresenter::start()
{
    if (m_thread.joinable()) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m_runMutex);
        m_stopRequested = false;
    }
    m_thread = std::thread([this] { run(); });
}

void SimulatedStateChannelPresenter::stop()
{
    {
        std::lock_guard<std::mutex> lock(m_runMutex);
        m_stopRequested = true;
    }
    m_runCondition.notify_all();
    if (m_thread.joinable()) {
        m_thread.join();
    }
}

void SimulatedStateChannelPresenter::run()
{
    std::chrono::steady_clock::time_point next{std::chrono::steady_clock::now()};
    for (;;) {
        const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - m_epoch;
        tick(elapsed.count());
        next += m_period;
        std::unique_lock<std::mutex> lock(m_runMutex);
        if (m_runCondition.wait_until(lock, next, [this] { return m_stopRequested; })) {
            return;
        }
    }
}

void SimulatedStateChannelPresenter::tick(double time)
{
    std::vector<std::pair<std::uint64_t, std::uint64_t>> received;  // (stateId, channelId)
    received.reserve(m_channels.size());
    {
        std::unique_lock<std::shared_mutex> lock(m_dataMutex);
        for (std::size_t i = 0; i < m_channels.size(); ++i) {
            const std::uint8_t code = m_sampler ? m_sampler(m_channels[i], time) : 0;
            const std::optional<std::uint64_t> valueId{stateValueId(m_channels[i].id, code)};
            if (!valueId) {
                continue;  // code sans valeur d'état correspondante : ignoré
            }
            State state;
            state.id = m_nextStateId++;
            state.channelId = m_channels[i].id;
            state.stateValueId = *valueId;
            state.timestamp = time;
            m_rings[i].push(state);
            received.emplace_back(state.id, state.channelId);
        }
    }

    // Notification hors du verrou de données : un observer peut relire le presenter.
    std::vector<std::shared_ptr<IStateChannelObserver>> observers;
    {
        std::lock_guard<std::mutex> lock(m_observersMutex);
        for (const std::weak_ptr<IStateChannelObserver>& weak : m_observers) {
            if (std::shared_ptr<IStateChannelObserver> observer{weak.lock()}) {
                observers.push_back(std::move(observer));
            }
        }
    }
    for (const std::shared_ptr<IStateChannelObserver>& observer : observers) {
        for (const auto& [stateId, channelId] : received) {
            observer->onStateReceived(stateId, channelId);
        }
    }
}

// -- lecture ----------------------------------------------------------------

std::optional<std::size_t> SimulatedStateChannelPresenter::channelIndex(std::uint64_t stateChannelId) const
{
    for (std::size_t i = 0; i < m_channels.size(); ++i) {
        if (m_channels[i].id == stateChannelId) {
            return i;
        }
    }
    return std::nullopt;
}

std::optional<std::uint64_t> SimulatedStateChannelPresenter::stateValueId(std::uint64_t channelId,
                                                                          std::uint8_t valueCode) const
{
    for (const StateValue& value : m_values) {
        if (value.channelId == channelId && value.valueCode == valueCode) {
            return value.id;
        }
    }
    return std::nullopt;
}

Result<bool, std::string> SimulatedStateChannelPresenter::addObserver(std::weak_ptr<IStateChannelObserver> observer)
{
    if (observer.expired()) {
        return Result<bool, std::string>(velaryon::core::err_tag, std::string("Observateur nul ou expiré."));
    }
    std::lock_guard<std::mutex> lock(m_observersMutex);
    m_observers.push_back(std::move(observer));
    return Result<bool, std::string>(velaryon::core::ok_tag, true);
}

Result<SimulatedStateChannelPresenter::StateChannel, std::string>
SimulatedStateChannelPresenter::getStateChannel(std::uint64_t stateChannelId) const
{
    const std::optional<std::size_t> index{channelIndex(stateChannelId)};
    if (!index) {
        return Result<StateChannel, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    return Result<StateChannel, std::string>(velaryon::core::ok_tag, m_channels[*index]);
}

Result<SimulatedStateChannelPresenter::StateValue, std::string>
SimulatedStateChannelPresenter::getStateValue(std::uint64_t stateValueIdToFind) const
{
    for (const StateValue& value : m_values) {
        if (value.id == stateValueIdToFind) {
            return Result<StateValue, std::string>(velaryon::core::ok_tag, value);
        }
    }
    return Result<StateValue, std::string>(velaryon::core::err_tag, std::string("Valeur d'état inconnue."));
}

Result<SimulatedStateChannelPresenter::State, std::string>
SimulatedStateChannelPresenter::getState(std::uint64_t stateId) const
{
    std::shared_lock<std::shared_mutex> lock(m_dataMutex);
    std::optional<State> found;
    for (const Ring& ring : m_rings) {
        ring.forEach([&](const State& state) {
            if (state.id == stateId) {
                found = state;
            }
        });
        if (found) {
            return Result<State, std::string>(velaryon::core::ok_tag, *found);
        }
    }
    return Result<State, std::string>(velaryon::core::err_tag, std::string("État inconnu ou plus conservé."));
}

Result<SimulatedStateChannelPresenter::State, std::string>
SimulatedStateChannelPresenter::getLatestState(std::uint64_t stateChannelId) const
{
    const std::optional<std::size_t> index{channelIndex(stateChannelId)};
    if (!index) {
        return Result<State, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    std::shared_lock<std::shared_mutex> lock(m_dataMutex);
    return m_rings[*index].latest();
}

Result<SimulatedStateChannelPresenter::IdList, std::string> SimulatedStateChannelPresenter::getAllStateChannelIds() const
{
    IdList ids;
    ids.reserve(m_channels.size());
    for (const StateChannel& channel : m_channels) {
        ids.push_back(channel.id);
    }
    return Result<IdList, std::string>(velaryon::core::ok_tag, std::move(ids));
}

Result<SimulatedStateChannelPresenter::IdList, std::string>
SimulatedStateChannelPresenter::getStateChannelIds(std::uint64_t sourceId) const
{
    IdList ids;
    for (const StateChannel& channel : m_channels) {
        if (channel.sourceId == sourceId) {
            ids.push_back(channel.id);
        }
    }
    return Result<IdList, std::string>(velaryon::core::ok_tag, std::move(ids));
}

Result<SimulatedStateChannelPresenter::IdList, std::string>
SimulatedStateChannelPresenter::getStateIds(std::uint64_t channelId) const
{
    const std::optional<std::size_t> index{channelIndex(channelId)};
    if (!index) {
        return Result<IdList, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    IdList ids;
    ids.reserve(RING_CAPACITY);
    std::shared_lock<std::shared_mutex> lock(m_dataMutex);
    m_rings[*index].forEach([&ids](const State& state) { ids.push_back(state.id); });
    return Result<IdList, std::string>(velaryon::core::ok_tag, std::move(ids));
}

Result<SimulatedStateChannelPresenter::IdList, std::string>
SimulatedStateChannelPresenter::getStateValueIds(std::uint64_t channelId) const
{
    if (!channelIndex(channelId)) {
        return Result<IdList, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    IdList ids;
    for (const StateValue& value : m_values) {
        if (value.channelId == channelId) {
            ids.push_back(value.id);
        }
    }
    return Result<IdList, std::string>(velaryon::core::ok_tag, std::move(ids));
}

} // namespace velaryon::data_simulation
