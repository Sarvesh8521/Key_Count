#pragma once

#include "keyscope/core/KeyboardLayout.hpp"

namespace keyscope::keyboard_mapper {

class StandardKeyboardLayouts {
public:
    [[nodiscard]] static core::KeyboardLayout qwertyFullSize();
    [[nodiscard]] static core::KeyboardLayout azertyFullSize();
    [[nodiscard]] static core::KeyboardLayout dvorakFullSize();
};

} // namespace keyscope::keyboard_mapper
