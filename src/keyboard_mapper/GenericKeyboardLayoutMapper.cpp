#include "keyscope/keyboard_mapper/GenericKeyboardLayoutMapper.hpp"
#include "keyscope/keyboard_mapper/StandardKeyboardLayouts.hpp"

#include <sstream>

namespace keyscope::keyboard_mapper {

core::KeyboardLayout GenericKeyboardLayoutMapper::detectLayout() const
{
    return StandardKeyboardLayouts::qwertyFullSize();
}

std::string GenericKeyboardLayoutMapper::keyName(const core::KeyIdentity& key) const
{
    if (key.virtualKey >= 'A' && key.virtualKey <= 'Z') {
        return std::string(1, static_cast<char>(key.virtualKey));
    }
    if (key.virtualKey >= '0' && key.virtualKey <= '9') {
        return std::string(1, static_cast<char>(key.virtualKey));
    }

    std::ostringstream stream;
    stream << "VK " << key.virtualKey << " / SC " << key.scanCode;
    return stream.str();
}

} // namespace keyscope::keyboard_mapper
