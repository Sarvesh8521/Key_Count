#pragma once

#include <cstdint>
#include <string>

namespace keyscope::core {

enum class KeyboardFormFactor {
    Unknown,
    FullSize,
    TenKeyLess,
    SixtyPercent,
    LaptopCompact,
};

struct KeyboardDevice {
    std::int64_t databaseId = 0;
    std::string deviceName;
    std::string devicePath;
    std::string vendorId;
    std::string productId;
    std::string layoutName;
    KeyboardFormFactor formFactor = KeyboardFormFactor::Unknown;
    bool external = false;
    bool present = true;
};

} // namespace keyscope::core
