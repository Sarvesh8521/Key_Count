#pragma once

#include "keyscope/core/IKeyStatsRepository.hpp"
#include "keyscope/core/IKeyboardLayoutMapper.hpp"
#include "keyscope/core/KeyEvent.hpp"
#include "keyscope/core/KeyStats.hpp"
#include "keyscope/utils/ThreadSafeQueue.hpp"

#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>

namespace keyscope::analytics {

class AnalyticsEngine {
public:
    AnalyticsEngine(
        std::shared_ptr<core::IKeyStatsRepository> repository,
        std::shared_ptr<core::IKeyboardLayoutMapper> layoutMapper,
        std::chrono::milliseconds flushInterval);
    ~AnalyticsEngine();

    AnalyticsEngine(const AnalyticsEngine&) = delete;
    AnalyticsEngine& operator=(const AnalyticsEngine&) = delete;

    void start();
    void stop() noexcept;
    void enqueue(core::KeyEvent event);
    void setDefaultKeyboardId(std::int64_t keyboardId) noexcept;

    [[nodiscard]] core::KeyStatsSnapshot snapshot() const;

private:
    struct StatsKey {
        std::int64_t keyboardId = 0;
        core::KeyIdentity key;

        [[nodiscard]] friend bool operator==(const StatsKey& lhs, const StatsKey& rhs) noexcept
        {
            return lhs.keyboardId == rhs.keyboardId && lhs.key == rhs.key;
        }
    };

    struct StatsKeyHash {
        [[nodiscard]] std::size_t operator()(const StatsKey& value) const noexcept
        {
            return std::hash<std::int64_t> {}(value.keyboardId) ^ (core::KeyIdentityHash {}(value.key) << 1U);
        }
    };

    void run();
    void recordPress(const core::KeyEvent& event);
    void flushPending();

    std::shared_ptr<core::IKeyStatsRepository> repository_;
    std::shared_ptr<core::IKeyboardLayoutMapper> layoutMapper_;
    std::chrono::milliseconds flushInterval_;
    utils::ThreadSafeQueue<core::KeyEvent> queue_;
    std::atomic_bool running_ = false;
    std::thread worker_;
    std::atomic<std::int64_t> defaultKeyboardId_ = 0;

    mutable std::mutex cacheMutex_;
    std::unordered_map<StatsKey, core::KeyUsageStats, StatsKeyHash> cache_;
    std::unordered_map<StatsKey, core::KeyUsageDelta, StatsKeyHash> pending_;
};

} // namespace keyscope::analytics
