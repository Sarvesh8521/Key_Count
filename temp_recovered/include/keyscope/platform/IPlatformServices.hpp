#pragma once

#include "keyscope/core/IAutoStartManager.hpp"
#include "keyscope/core/IKeyboardDeviceProvider.hpp"
#include "keyscope/core/IKeyboardLayoutMapper.hpp"
#include "keyscope/core/IKeyboardMonitor.hpp"

#include <memory>

namespace keyscope::platform {

class IPlatformServices {
public:
    virtual ~IPlatformServices() = default;

    [[nodiscard]] virtual std::unique_ptr<core::IKeyboardMonitor> createKeyboardMonitor() const = 0;
    [[nodiscard]] virtual std::unique_ptr<core::IKeyboardDeviceProvider> createKeyboardDeviceProvider() const = 0;
    [[nodiscard]] virtual std::unique_ptr<core::IKeyboardLayoutMapper> createKeyboardLayoutMapper() const = 0;
    [[nodiscard]] virtual std::unique_ptr<core::IAutoStartManager> createAutoStartManager() const = 0;
};

[[nodiscard]] std::unique_ptr<IPlatformServices> createPlatformServices();

} // namespace keyscope::platform
