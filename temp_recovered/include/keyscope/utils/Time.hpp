#pragma once

#include <chrono>
#include <string>

namespace keyscope::utils {

[[nodiscard]] std::string toIso8601Utc(std::chrono::system_clock::time_point value);
[[nodiscard]] std::chrono::system_clock::time_point fromIso8601Utc(const std::string& value);
[[nodiscard]] std::string localDay(std::chrono::system_clock::time_point value);

} // namespace keyscope::utils
