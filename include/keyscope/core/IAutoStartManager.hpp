#pragma once

#include <filesystem>

namespace keyscope::core {

class IAutoStartManager {
public:
    virtual ~IAutoStartManager() = default;

    [[nodiscard]] virtual bool isEnabled() const = 0;
    virtual void setEnabled(bool enabled, const std::filesystem::path& executablePath) = 0;
};

} // namespace keyscope::core
