#pragma once

#include "keyscope/core/IAutoStartManager.hpp"

namespace keyscope::platform::windows {

class WindowsAutoStartManager final : public core::IAutoStartManager {
public:
    [[nodiscard]] bool isEnabled() const override;
    void setEnabled(bool enabled, const std::filesystem::path& executablePath) override;
};

} // namespace keyscope::platform::windows
