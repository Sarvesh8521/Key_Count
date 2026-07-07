#include "keyscope/utils/Time.hpp"

#include <ctime>
#include <iomanip>
#include <sstream>

namespace keyscope::utils {
namespace {

[[nodiscard]] std::tm toUtcTm(const std::time_t value)
{
    std::tm tm {};
#if defined(_WIN32)
    gmtime_s(&tm, &value);
#else
    gmtime_r(&value, &tm);
#endif
    return tm;
}

[[nodiscard]] std::tm toLocalTm(const std::time_t value)
{
    std::tm tm {};
#if defined(_WIN32)
    localtime_s(&tm, &value);
#else
    localtime_r(&value, &tm);
#endif
    return tm;
}

} // namespace

std::string toIso8601Utc(const std::chrono::system_clock::time_point value)
{
    const auto time = std::chrono::system_clock::to_time_t(value);
    const auto tm = toUtcTm(time);

    std::ostringstream stream;
    stream << std::put_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
    return stream.str();
}

std::chrono::system_clock::time_point fromIso8601Utc(const std::string& value)
{
    std::tm tm {};
    std::istringstream stream(value);
    stream >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
    if (stream.fail()) {
        return {};
    }

#if defined(_WIN32)
    const auto time = _mkgmtime(&tm);
#else
    const auto time = timegm(&tm);
#endif
    return std::chrono::system_clock::from_time_t(time);
}

std::string localDay(const std::chrono::system_clock::time_point value)
{
    const auto time = std::chrono::system_clock::to_time_t(value);
    const auto tm = toLocalTm(time);

    std::ostringstream stream;
    stream << std::put_time(&tm, "%Y-%m-%d");
    return stream.str();
}

} // namespace keyscope::utils
