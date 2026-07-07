#pragma once

#include <chrono>
#include <cstdint>
#include <optional>

namespace keyscope::core {

struct Session {
    std::int64_t id = 0;
    std::chrono::system_clock::time_point startedAt = std::chrono::system_clock::now();
    std::optional<std::chrono::system_clock::time_point> endedAt;
};

} // namespace keyscope::core
