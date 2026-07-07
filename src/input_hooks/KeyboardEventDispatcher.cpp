#include "keyscope/input_hooks/KeyboardEventDispatcher.hpp"

#include <utility>

namespace keyscope::input_hooks {

KeyboardEventDispatcher::KeyboardEventDispatcher(std::unique_ptr<core::IKeyboardMonitor> monitor)
    : monitor_(std::move(monitor))
{
}

KeyboardEventDispatcher::~KeyboardEventDispatcher()
{
    stop();
}

void KeyboardEventDispatcher::setSink(Sink sink)
{
    monitor_->setEventCallback([this, sink = std::move(sink)](core::KeyEvent event) {
        observedEventCount_.fetch_add(1, std::memory_order_relaxed);
        if (sink) {
            sink(std::move(event));
        }
    });
}

void KeyboardEventDispatcher::start()
{
    monitor_->start();
}

void KeyboardEventDispatcher::stop() noexcept
{
    monitor_->stop();
}

bool KeyboardEventDispatcher::isRunning() const noexcept
{
    return monitor_->isRunning();
}

std::uint64_t KeyboardEventDispatcher::observedEventCount() const noexcept
{
    return observedEventCount_.load(std::memory_order_relaxed);
}

} // namespace keyscope::input_hooks
