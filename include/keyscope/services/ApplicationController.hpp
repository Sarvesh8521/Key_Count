#pragma once

#include "keyscope/analytics/AnalyticsEngine.hpp"
#include "keyscope/core/IAutoStartManager.hpp"
#include "keyscope/core/IKeyboardDeviceProvider.hpp"
#include "keyscope/core/IKeyboardLayoutMapper.hpp"
#include "keyscope/core/IKeyboardMonitor.hpp"
#include "keyscope/core/IKeyStatsRepository.hpp"
#include "keyscope/input_hooks/KeyboardEventDispatcher.hpp"
#include "keyscope/core/KeyboardDevice.hpp"
#include "keyscope/platform/IPlatformServices.hpp"
#include "keyscope/utils/Config.hpp"

#include <memory>
#include <mutex>
#include <filesystem>
#include <vector>

namespace keyscope::services {

class ApplicationController {
public:
    ApplicationController(
        utils::AppConfig config,
        std::unique_ptr<platform::IPlatformServices> platform,
        std::shared_ptr<core::IKeyStatsRepository> repository);
    ~ApplicationController();

    ApplicationController(const ApplicationController&) = delete;
    ApplicationController& operator=(const ApplicationController&) = delete;

    void start();
    void stop() noexcept;

    [[nodiscard]] core::KeyboardLayout layout() const;
    [[nodiscard]] std::vector<core::KeyboardDevice> devices() const;
    [[nodiscard]] core::KeyStatsSnapshot snapshot() const;
    [[nodiscard]] bool autoStartEnabled() const;
    void setAutoStartEnabled(bool enabled, const std::filesystem::path& executablePath);

private:
    utils::AppConfig config_;
    std::shared_ptr<core::IKeyStatsRepository> repository_;
    std::unique_ptr<input_hooks::KeyboardEventDispatcher> inputDispatcher_;
    std::unique_ptr<core::IKeyboardDeviceProvider> deviceProvider_;
    std::shared_ptr<core::IKeyboardLayoutMapper> layoutMapper_;
    std::unique_ptr<core::IAutoStartManager> autoStartManager_;
    std::unique_ptr<analytics::AnalyticsEngine> analytics_;

    mutable std::mutex devicesMutex_;
    std::vector<core::KeyboardDevice> devices_;
    core::Session session_;
    bool started_ = false;
};

} // namespace keyscope::services
