#pragma once

#include "keyscope/core/IKeyboardMonitor.hpp"

#include <atomic>
#include <cstdint>
#include <memory>

namespace keyscope::input_hooks {

class KeyboardEventDispatcher {
public:
    using Sink = core::IKeyboardMonitor::EventCallback;

    explicit KeyboardEventDispatcher(std::unique_ptr<core::IKeyboardMonitor> monitor);
    ~KeyboardEventDispatcher();

    KeyboardEventDispatcher(const KeyboardEventDispatcher&) = delete;
    KeyboardEventDispatcher& operator=(const KeyboardEventDispatcher&) = delete;

    void setSink(Sink sink);
    void start();
    void stop() noexcept;

    [[nodiscard]] bool isRunning() const noexcept;
    [[nodiscard]] std::uint64_t observedEventCount() const noexcept;

private:
    std::unique_ptr<core::IKeyboardMonitor> monitor_;
    std::atomic_uint64_t observedEventCount_ = 0;
};

} // namespace keyscope::input_hooks
