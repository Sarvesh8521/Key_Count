#pragma once

#include "keyscope/core/KeyEvent.hpp"
#include "keyscope/core/KeyboardLayout.hpp"

#include <string>

namespace keyscope::core {

class IKeyboardLayoutMapper {
public:
    virtual ~IKeyboardLayoutMapper() = default;

    [[nodiscard]] virtual KeyboardLayout detectLayout() const = 0;
    [[nodiscard]] virtual std::string keyName(const KeyIdentity& key) const = 0;
};

} // namespace keyscope::core
