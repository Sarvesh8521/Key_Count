#include "keyscope/analytics/AnalyticsEngine.hpp"
#include "keyscope/utils/Logger.hpp"

#include <algorithm>
#include <utility>

namespace keyscope::analytics {

AnalyticsEngine::AnalyticsEngine(
    std::shared_ptr<core::IKeyStatsRepository> repository,
    std::shared_ptr<core::IKeyboardLayoutMapper> layoutMapper,
    std::chrono::milliseconds flushInterval)
    : repository_(std::move(repository))
    , layoutMapper_(std::move(layoutMapper))
    , flushInterval_(flushInterval)
{
}

AnalyticsEngine::~AnalyticsEngine()
{
    stop();
}

void AnalyticsEngine::start()
{
    if (running_.exchange(true)) {
        return;
    }
    {
        const auto persisted = repository_->loadSnapshot();
        std::lock_guard lock(cacheMutex_);
        for (const auto& stats : persisted.keys) {
            const StatsKey statsKey { .keyboardId = stats.keyboardId, .key = stats.key };
            cache_[statsKey] = stats;
        }
    }
    worker_ = std::thread(&AnalyticsEngine::run, this);
}

void AnalyticsEngine::stop() noexcept
{
    if (!running_.exchange(false)) {
        return;
    }
    queue_.close();
    if (worker_.joinable()) {
        worker_.join();
    }

    try {
        flushPending();
    } catch (const std::exception& ex) {
        utils::Logger::instance()->error("Final analytics flush failed: {}", ex.what());
    }
}

void AnalyticsEngine::enqueue(core::KeyEvent event)
{
    queue_.push(std::move(event));
}

void AnalyticsEngine::setDefaultKeyboardId(const std::int64_t keyboardId) noexcept
{
    defaultKeyboardId_.store(keyboardId);
}

core::KeyStatsSnapshot AnalyticsEngine::snapshot() const
{
    std::lock_guard lock(cacheMutex_);
    core::KeyStatsSnapshot result;
    result.keys.reserve(cache_.size());
    for (const auto& [_, stats] : cache_) {
        result.totalPresses += stats.pressCount;
        result.keys.push_back(stats);
    }
    std::sort(result.keys.begin(), result.keys.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.pressCount > rhs.pressCount;
    });
    return result;
}

void AnalyticsEngine::run()
{
    auto nextFlush = std::chrono::steady_clock::now() + flushInterval_;
    while (running_.load()) {
        if (auto event = queue_.waitPopFor(std::chrono::milliseconds(50))) {
            recordPress(*event);
        }

        const auto now = std::chrono::steady_clock::now();
        if (now >= nextFlush) {
            flushPending();
            nextFlush = now + flushInterval_;
        }
    }
}

void AnalyticsEngine::recordPress(const core::KeyEvent& event)
{
    if (event.state != core::KeyState::Pressed || event.injected) {
        return;
    }

    const auto keyboardId = event.keyboardDatabaseId.value_or(defaultKeyboardId_.load());
    if (keyboardId <= 0) {
        return;
    }

    const core::KeyIdentity key {
        .virtualKey = event.virtualKey,
        .scanCode = event.scanCode,
    };
    const auto keyName = layoutMapper_ ? layoutMapper_->keyName(key) : std::to_string(event.virtualKey);

    std::lock_guard lock(cacheMutex_);
    const StatsKey statsKey { .keyboardId = keyboardId, .key = key };

    auto& stats = cache_[statsKey];
    stats.keyboardId = keyboardId;
    stats.key = key;
    stats.keyName = keyName;
    stats.pressCount += 1;
    stats.sessionPressCount += 1;
    stats.lastPressed = event.timestamp;

    auto& pending = pending_[statsKey];
    pending.keyboardId = keyboardId;
    pending.key = key;
    pending.keyName = keyName;
    pending.pressDelta += 1;
    pending.lastPressed = event.timestamp;
}

void AnalyticsEngine::flushPending()
{
    std::vector<core::KeyUsageDelta> batch;
    {
        std::lock_guard lock(cacheMutex_);
        batch.reserve(pending_.size());
        for (const auto& [_, delta] : pending_) {
            batch.push_back(delta);
        }
        pending_.clear();
    }

    if (!batch.empty()) {
        repository_->applyBatch(batch);
    }
}

} // namespace keyscope::analytics
