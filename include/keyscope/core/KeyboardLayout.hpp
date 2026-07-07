#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace keyscope::core {

enum class LayoutFamily {
    Unknown,
    Qwerty,
    Azerty,
    Dvorak,
};

struct VisualKey {
    std::int32_t virtualKey = 0;
    std::int32_t scanCode = 0;
    std::string label;
    int row = 0;
    double x = 0.0;
    double width = 1.0;
    double height = 1.0;
};

struct KeyboardLayout {
    std::string name = "Unknown";
    LayoutFamily family = LayoutFamily::Unknown;
    std::vector<VisualKey> keys;
};

} // namespace keyscope::core
