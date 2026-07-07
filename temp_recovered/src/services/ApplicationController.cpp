#include "keyscope/services/ApplicationController.hpp"
#include "keyscope/utils/Logger.hpp"

#include <algorithm>
#include <utility>

namespace keyscope::services {

ApplicationController::ApplicationController(
    utils::AppConfig config,
    std::unique_ptr<platform::IPlatformServices> platform,
    std::shared_ptr<core::IKeyStatsRepository> repository)
    : config_(std::move(config))
    , repository_(std::move(repository))
{
    inputDispatcher_ = std::make_unique<input_hooks::KeyboardEventDispatcher>(platform->createKeyboardMonitor());
    deviceProvider_ = platform->createKeyboardDeviceProvider();
    layoutMapper_ = std::shared_ptr<core::IKeyboardLayoutMapper>(std::move(platform->createKeyboardLayoutMapper()));
    autoStartManager_ = platform->createAutoStartManager();
    analytics_ = std::make_unique<analytics::AnalyticsEngine>(repository_, layoutMapper_, config_.analyticsFlushInterval);
}

ApplicationController::~ApplicationController()
{
    stop();
}

void ApplicationController::start()
{
    if (started_) {
        return;
    }

    repository_->initialize();
    session_ = repository_->startSession();

    auto detectedDevices = deviceProvider_->detectKeyboards();
    if (detectedDevices.empty()) {
        detectedDevices.push_back(core::KeyboardDevice {
            .deviceName = "Default Keyboard",
            .layoutName = layoutMapper_->detectLayout().name,
            .present = true,
        });
    }

    for (auto& device : detectedDevices) {
        if (device.layoutName.empty()) {
            device.layoutName = layoutMapper_->detectLayout().name;
        }
        device.databaseId = repository_->upsertKeyboard(device);
    }

    {
        std::lock_guard lock(devicesMutex_);
        devices_ = detectedDevices;
    }

    try {
        analytics_->setDefaultKeyboardId(detectedDevices.front().databaseId);
        analytics_->start();

        inputDispatcher_->setSink([this](core::KeyEvent event) {
            analytics_->enqueue(std::move(event));
        });
        inputDispatcher_->start();
        started_ = true;
    } catch (...) {
        analytics_->stop();
        repository_->endSession(session_.id);
        throw;
    }
    utils::Logger::instance()->info("KeyScope started with {} detected keyboard device(s)", detectedDevices.size());
}

void ApplicationController::stop() noexcept
{
    if (!started_) {
        return;
    }

    try {
        inputDispatcher_->stop();
        analytics_->stop();
        repository_->endSession(session_.id);
    } catch (const std::exception& ex) {
        utils::Logger::instance()->error("Application shutdown error: {}", ex.what());
    }
    started_ = false;
}

core::KeyboardLayout ApplicationController::layout() const
{
    return layoutMapper_->detectLayout();
}

std::vector<core::KeyboardDevice> ApplicationController::devices() const
{
    std::lock_guard lock(devicesMutex_);
    return devices_;
}

core::KeyStatsSnapshot ApplicationController::snapshot() const
{
    return analytics_->snapshot();
}

bool ApplicationController::autoStartEnabled() const
{
    return autoStartManager_->isEnabled();
}

void ApplicationController::setAutoStartEnabled(const bool enabled, const std::filesystem::path& executablePath)
{
    autoStartManager_->setEnabled(enabled, executablePath);
}

} // namespace keyscope::services
