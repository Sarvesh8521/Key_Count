#pragma once

#include <stdexcept>
#include <string>
#include <system_error>

namespace keyscope::utils {

class KeyScopeError : public std::runtime_error {
public:
    explicit KeyScopeError(const std::string& message)
        : std::runtime_error(message)
    {
    }
};

class PlatformError : public KeyScopeError {
public:
    PlatformError(const std::string& operation, unsigned long errorCode);

    [[nodiscard]] unsigned long errorCode() const noexcept { return errorCode_; }

private:
    unsigned long errorCode_ = 0;
};

} // namespace keyscope::utils
