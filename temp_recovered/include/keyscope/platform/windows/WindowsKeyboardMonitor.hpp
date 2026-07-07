#pragma once

#include "keyscope/core/IKeyboardMonitor.hpp"

#include <atomic>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <thread>

namespace keyscope::platform::windows {

class WindowsKeyboardMonitor final : public core::IKeyboardMonitor {
public:
    WindowsKeyboardMonitor();
    ~WindowsKeyboardMonitor() override;

    WindowsKeyboardMonitor(const WindowsKeyboardMonitor&) = delete;
    WindowsKeyboardMonitor& operator=(const WindowsKeyboardMonitor&) = delete;

    void setEventCallback(EventCallback callback) override;
    void start() override;
    void stop() noexcept override;
    [[nodiscard]] bool isRunning() const noexcept override;
    void publish(core::KeyEvent event) const;

private:
    void runHookLoop(std::promise<void> started);

    mutable std::mutex callbackMutex_;
    EventCallback callback_;
    std::atomic_bool running_ = false;
    std::thread hookThread_;
    unsigned long hookThreadId_ = 0;
    void* hookHandle_ = nullptr;
};

} // namespace keyscope::platform::windows
