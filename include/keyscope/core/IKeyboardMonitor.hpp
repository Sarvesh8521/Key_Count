#pragma once

#include "keyscope/core/KeyEvent.hpp"

#include <functional>

namespace keyscope::core {

class IKeyboardMonitor {
public:
    using EventCallback = std::function<void(KeyEvent)>;

    virtual ~IKeyboardMonitor() = default;

    virtual void setEventCallback(EventCallback callback) = 0;
    virtual void start() = 0;
    virtual void stop() noexcept = 0;
    [[nodiscard]] virtual bool isRunning() const noexcept = 0;
};

} // namespace keyscope::core
