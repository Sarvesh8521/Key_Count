#include "keyscope/platform/windows/WindowsKeyboardMonitor.hpp"
#include "keyscope/utils/Error.hpp"
#include "keyscope/utils/Logger.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace keyscope::platform::windows {
namespace {

WindowsKeyboardMonitor* gActiveMonitor = nullptr;

[[nodiscard]] core::KeyState stateFromMessage(const WPARAM message) noexcept
{
    return (message == WM_KEYDOWN || message == WM_SYSKEYDOWN) ? core::KeyState::Pressed : core::KeyState::Released;
}

LRESULT CALLBACK keyboardHookProc(const int code, const WPARAM wParam, const LPARAM lParam)
{
    if (code == HC_ACTION && gActiveMonitor != nullptr) {
        const auto* hook = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        if (hook != nullptr && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN || wParam == WM_KEYUP || wParam == WM_SYSKEYUP)) {
            core::KeyEvent event;
            event.virtualKey = static_cast<std::int32_t>(hook->vkCode);
            event.scanCode = static_cast<std::int32_t>(hook->scanCode);
            event.state = stateFromMessage(wParam);
            event.timestamp = std::chrono::system_clock::now();
            event.injected = (hook->flags & LLKHF_INJECTED) != 0;
            gActiveMonitor->publish(std::move(event));
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

} // namespace

WindowsKeyboardMonitor::WindowsKeyboardMonitor() = default;

WindowsKeyboardMonitor::~WindowsKeyboardMonitor()
{
    stop();
}

void WindowsKeyboardMonitor::setEventCallback(EventCallback callback)
{
    std::lock_guard lock(callbackMutex_);
    callback_ = std::move(callback);
}

void WindowsKeyboardMonitor::start()
{
    if (running_.exchange(true)) {
        return;
    }

    std::promise<void> started;
    auto ready = started.get_future();
    hookThread_ = std::thread([this, started = std::move(started)]() mutable {
        runHookLoop(std::move(started));
    });

    try {
        ready.get();
    } catch (...) {
        if (hookThread_.joinable()) {
            hookThread_.join();
        }
        throw;
    }
}

void WindowsKeyboardMonitor::stop() noexcept
{
    if (!running_.exchange(false)) {
        return;
    }

    if (hookThreadId_ != 0) {
        PostThreadMessageW(hookThreadId_, WM_QUIT, 0, 0);
    }
    if (hookThread_.joinable()) {
        hookThread_.join();
    }
}

bool WindowsKeyboardMonitor::isRunning() const noexcept
{
    return running_.load();
}

void WindowsKeyboardMonitor::runHookLoop(std::promise<void> started)
{
    hookThreadId_ = GetCurrentThreadId();
    gActiveMonitor = this;
    hookHandle_ = SetWindowsHookExW(WH_KEYBOARD_LL, keyboardHookProc, GetModuleHandleW(nullptr), 0);
    if (hookHandle_ == nullptr) {
        running_.store(false);
        started.set_exception(std::make_exception_ptr(utils::PlatformError("SetWindowsHookExW(WH_KEYBOARD_LL)", GetLastError())));
        return;
    }
    started.set_value();

    MSG message {};
    while (running_.load() && GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (hookHandle_ != nullptr) {
        UnhookWindowsHookEx(reinterpret_cast<HHOOK>(hookHandle_));
        hookHandle_ = nullptr;
    }
    gActiveMonitor = nullptr;
}

void WindowsKeyboardMonitor::publish(core::KeyEvent event) const
{
    EventCallback callback;
    {
        std::lock_guard lock(callbackMutex_);
        callback = callback_;
    }

    if (callback) {
        callback(std::move(event));
    }
}

} // namespace keyscope::platform::windows
