#include "velaryon/data_simulation/SimulatedTelemetryChannelPresenter.hpp"

#include <utility>

namespace velaryon::data_simulation {

using velaryon::core::Result;

namespace {

const std::string kUnknownChannel = "Canal de télémétrie inconnu.";

} // namespace

SimulatedTelemetryChannelPresenter::SimulatedTelemetryChannelPresenter(
    std::vector<TelemetryChannel> channels, Sampler sampler, std::chrono::milliseconds period,
    std::chrono::steady_clock::time_point epoch)
    : m_channels(std::move(channels))
    , m_sampler(std::move(sampler))
    , m_period(period)
    , m_epoch(epoch)
    , m_rings(m_channels.size())  // emplacements alloués une fois pour toutes
{
}

SimulatedTelemetryChannelPresenter::~SimulatedTelemetryChannelPresenter()
{
    stop();
}

// -- thread émetteur --------------------------------------------------------

void SimulatedTelemetryChannelPresenter::start()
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

void SimulatedTelemetryChannelPresenter::stop()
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

void SimulatedTelemetryChannelPresenter::run()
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

void SimulatedTelemetryChannelPresenter::tick(double time)
{
    std::vector<std::pair<std::uint64_t, std::uint64_t>> received;  // (telemetryId, channelId)
    received.reserve(m_channels.size());
    {
        std::unique_lock<std::shared_mutex> lock(m_dataMutex);
        for (std::size_t i = 0; i < m_channels.size(); ++i) {
            Telemetry sample;
            sample.id = m_nextTelemetryId++;
            sample.telemetryChannelId = m_channels[i].id;
            sample.value = m_sampler ? m_sampler(m_channels[i], time) : 0.0;
            sample.timestamp = time;
            m_rings[i].push(sample);
            received.emplace_back(sample.id, sample.telemetryChannelId);
        }
    }

    // Notification hors du verrou de données : un observer peut relire le presenter.
    std::vector<std::shared_ptr<ITelemetryChannelObserver>> observers;
    {
        std::lock_guard<std::mutex> lock(m_observersMutex);
        for (const std::weak_ptr<ITelemetryChannelObserver>& weak : m_observers) {
            if (std::shared_ptr<ITelemetryChannelObserver> observer{weak.lock()}) {
                observers.push_back(std::move(observer));
            }
        }
    }
    for (const std::shared_ptr<ITelemetryChannelObserver>& observer : observers) {
        for (const auto& [telemetryId, channelId] : received) {
            observer->onTelemetryReceived(telemetryId, channelId);
        }
    }
}

// -- lecture ----------------------------------------------------------------

std::optional<std::size_t> SimulatedTelemetryChannelPresenter::channelIndex(std::uint64_t telemetryChannelId) const
{
    for (std::size_t i = 0; i < m_channels.size(); ++i) {
        if (m_channels[i].id == telemetryChannelId) {
            return i;
        }
    }
    return std::nullopt;
}

Result<SimulatedTelemetryChannelPresenter::TelemetryChannel, std::string>
SimulatedTelemetryChannelPresenter::getTelemetryChannel(std::uint64_t telemetryChannelId) const
{
    const std::optional<std::size_t> index{channelIndex(telemetryChannelId)};
    if (!index) {
        return Result<TelemetryChannel, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    return Result<TelemetryChannel, std::string>(velaryon::core::ok_tag, m_channels[*index]);
}

Result<SimulatedTelemetryChannelPresenter::TelemetryChannelConstraint, std::string>
SimulatedTelemetryChannelPresenter::getTelemetryChannelConstraint(std::uint64_t) const
{
    return Result<TelemetryChannelConstraint, std::string>(
        velaryon::core::err_tag, std::string("Aucune contrainte de télémétrie simulée."));
}

Result<SimulatedTelemetryChannelPresenter::Calibration, std::string>
SimulatedTelemetryChannelPresenter::getCalibration(std::uint64_t) const
{
    return Result<Calibration, std::string>(velaryon::core::err_tag, std::string("Aucune calibration simulée."));
}

Result<SimulatedTelemetryChannelPresenter::Telemetry, std::string>
SimulatedTelemetryChannelPresenter::getTelemetry(std::uint64_t telemetryId) const
{
    std::shared_lock<std::shared_mutex> lock(m_dataMutex);
    std::optional<Telemetry> found;
    for (const Ring& ring : m_rings) {
        ring.forEach([&](const Telemetry& sample) {
            if (sample.id == telemetryId) {
                found = sample;
            }
        });
        if (found) {
            return Result<Telemetry, std::string>(velaryon::core::ok_tag, *found);
        }
    }
    return Result<Telemetry, std::string>(velaryon::core::err_tag,
                                          std::string("Échantillon inconnu ou plus conservé."));
}

Result<SimulatedTelemetryChannelPresenter::Telemetry, std::string>
SimulatedTelemetryChannelPresenter::getLatestTelemetry(std::uint64_t telemetryChannelId) const
{
    const std::optional<std::size_t> index{channelIndex(telemetryChannelId)};
    if (!index) {
        return Result<Telemetry, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    std::shared_lock<std::shared_mutex> lock(m_dataMutex);
    return m_rings[*index].latest();
}

Result<SimulatedTelemetryChannelPresenter::IdList, std::string>
SimulatedTelemetryChannelPresenter::getAllTelemetryChannelIds() const
{
    IdList ids;
    ids.reserve(m_channels.size());
    for (const TelemetryChannel& channel : m_channels) {
        ids.push_back(channel.id);
    }
    return Result<IdList, std::string>(velaryon::core::ok_tag, std::move(ids));
}

Result<SimulatedTelemetryChannelPresenter::IdList, std::string>
SimulatedTelemetryChannelPresenter::getTelemetryChannelIds(std::uint64_t sourceId) const
{
    IdList ids;
    for (const TelemetryChannel& channel : m_channels) {
        if (channel.sourceId == sourceId) {
            ids.push_back(channel.id);
        }
    }
    return Result<IdList, std::string>(velaryon::core::ok_tag, std::move(ids));
}

Result<SimulatedTelemetryChannelPresenter::IdList, std::string>
SimulatedTelemetryChannelPresenter::getTelemetryChannelConstraintIds(std::uint64_t telemetryChannelId) const
{
    if (!channelIndex(telemetryChannelId)) {
        return Result<IdList, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    return Result<IdList, std::string>(velaryon::core::ok_tag, IdList{});
}

Result<SimulatedTelemetryChannelPresenter::IdList, std::string>
SimulatedTelemetryChannelPresenter::getCalibrationIds(std::uint64_t telemetryChannelId) const
{
    if (!channelIndex(telemetryChannelId)) {
        return Result<IdList, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    return Result<IdList, std::string>(velaryon::core::ok_tag, IdList{});
}

Result<SimulatedTelemetryChannelPresenter::IdList, std::string>
SimulatedTelemetryChannelPresenter::getTelemetryIds(std::uint64_t telemetryChannelId) const
{
    const std::optional<std::size_t> index{channelIndex(telemetryChannelId)};
    if (!index) {
        return Result<IdList, std::string>(velaryon::core::err_tag, kUnknownChannel);
    }
    IdList ids;
    ids.reserve(RING_CAPACITY);
    std::shared_lock<std::shared_mutex> lock(m_dataMutex);
    m_rings[*index].forEach([&ids](const Telemetry& sample) { ids.push_back(sample.id); });
    return Result<IdList, std::string>(velaryon::core::ok_tag, std::move(ids));
}

Result<bool, std::string>
SimulatedTelemetryChannelPresenter::addObserver(std::weak_ptr<ITelemetryChannelObserver> observer)
{
    if (observer.expired()) {
        return Result<bool, std::string>(velaryon::core::err_tag, std::string("Observateur nul ou expiré."));
    }
    std::lock_guard<std::mutex> lock(m_observersMutex);
    m_observers.push_back(std::move(observer));
    return Result<bool, std::string>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::data_simulation
