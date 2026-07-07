#include "keyscope/platform/IPlatformServices.hpp"
#include "keyscope/keyboard_mapper/GenericKeyboardLayoutMapper.hpp"

#include <utility>

#if defined(_WIN32)
#include "keyscope/platform/windows/WindowsAutoStartManager.hpp"
#include "keyscope/platform/windows/WindowsKeyboardDeviceProvider.hpp"
#include "keyscope/platform/windows/WindowsKeyboardLayoutMapper.hpp"
#include "keyscope/platform/windows/WindowsKeyboardMonitor.hpp"
#endif

namespace keyscope::platform {
namespace {

#if defined(_WIN32)
class WindowsPlatformServices final : public IPlatformServices {
public:
    [[nodiscard]] std::unique_ptr<core::IKeyboardMonitor> createKeyboardMonitor() const override
    {
        return std::make_unique<windows::WindowsKeyboardMonitor>();
    }

    [[nodiscard]] std::unique_ptr<core::IKeyboardDeviceProvider> createKeyboardDeviceProvider() const override
    {
        return std::make_unique<windows::WindowsKeyboardDeviceProvider>();
    }

    [[nodiscard]] std::unique_ptr<core::IKeyboardLayoutMapper> createKeyboardLayoutMapper() const override
    {
        return std::make_unique<windows::WindowsKeyboardLayoutMapper>();
    }

    [[nodiscard]] std::unique_ptr<core::IAutoStartManager> createAutoStartManager() const override
    {
        return std::make_unique<windows::WindowsAutoStartManager>();
    }
};
#else
class NullAutoStartManager final : public core::IAutoStartManager {
public:
    [[nodiscard]] bool isEnabled() const override { return false; }
    void setEnabled(bool, const std::filesystem::path&) override {}
};

class NullKeyboardMonitor final : public core::IKeyboardMonitor {
public:
    void setEventCallback(EventCallback callback) override { callback_ = std::move(callback); }
    void start() override {}
    void stop() noexcept override {}
    [[nodiscard]] bool isRunning() const noexcept override { return false; }

private:
    EventCallback callback_;
};

class GenericDeviceProvider final : public core::IKeyboardDeviceProvider {
public:
    [[nodiscard]] std::vector<core::KeyboardDevice> detectKeyboards() override
    {
        return { core::KeyboardDevice { .deviceName = "Default Keyboard", .layoutName = "Generic", .present = true } };
    }
};

class GenericPlatformServices final : public IPlatformServices {
public:
    [[nodiscard]] std::unique_ptr<core::IKeyboardMonitor> createKeyboardMonitor() const override
    {
        return std::make_unique<NullKeyboardMonitor>();
    }

    [[nodiscard]] std::unique_ptr<core::IKeyboardDeviceProvider> createKeyboardDeviceProvider() const override
    {
        return std::make_unique<GenericDeviceProvider>();
    }

    [[nodiscard]] std::unique_ptr<core::IKeyboardLayoutMapper> createKeyboardLayoutMapper() const override
    {
        return std::make_unique<keyboard_mapper::GenericKeyboardLayoutMapper>();
    }

    [[nodiscard]] std::unique_ptr<core::IAutoStartManager> createAutoStartManager() const override
    {
        return std::make_unique<NullAutoStartManager>();
    }
};
#endif

} // namespace

std::unique_ptr<IPlatformServices> createPlatformServices()
{
#if defined(_WIN32)
    return std::make_unique<WindowsPlatformServices>();
#else
    return std::make_unique<GenericPlatformServices>();
#endif
}

} // namespace keyscope::platform
