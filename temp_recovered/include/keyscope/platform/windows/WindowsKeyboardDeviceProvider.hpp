#pragma once

#include "keyscope/core/IKeyboardDeviceProvider.hpp"

namespace keyscope::platform::windows {

class WindowsKeyboardDeviceProvider final : public core::IKeyboardDeviceProvider {
public:
    [[nodiscard]] std::vector<core::KeyboardDevice> detectKeyboards() override;
};

} // namespace keyscope::platform::windows
