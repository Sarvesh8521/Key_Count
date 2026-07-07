#pragma once

#include "keyscope/core/KeyEvent.hpp"

#include <chrono>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace keyscope::core {

struct KeyUsageStats {
    std::int64_t keyboardId = 0;
    KeyIdentity key;
    std::string keyName;
    std::uint64_t pressCount = 0;
    std::uint64_t sessionPressCount = 0;
    std::chrono::system_clock::time_point lastPressed {};
};

struct KeyUsageDelta {
    std::int64_t keyboardId = 0;
    KeyIdentity key;
    std::string keyName;
    std::uint64_t pressDelta = 0;
    std::chrono::system_clock::time_point lastPressed {};
};

struct KeyStatsSnapshot {
    std::vector<KeyUsageStats> keys;
    std::uint64_t totalPresses = 0;
    std::chrono::system_clock::time_point capturedAt = std::chrono::system_clock::now();
};

} // namespace keyscope::core
