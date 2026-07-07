#pragma once

#include "keyscope/core/KeyboardDevice.hpp"

#include <vector>

namespace keyscope::core {

class IKeyboardDeviceProvider {
public:
    virtual ~IKeyboardDeviceProvider() = default;

    [[nodiscard]] virtual std::vector<KeyboardDevice> detectKeyboards() = 0;
};

} // namespace keyscope::core
