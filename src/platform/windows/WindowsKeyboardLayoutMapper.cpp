#include "keyscope/platform/windows/WindowsKeyboardLayoutMapper.hpp"
#include "keyscope/keyboard_mapper/StandardKeyboardLayouts.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <array>
#include <sstream>

namespace keyscope::platform::windows {
namespace {

[[nodiscard]] std::string wideToUtf8(const std::wstring& value)
{
    if (value.empty()) {
        return {};
    }
    const auto length = WideCharToMultiByte(CP_UTF8, 0, value.c_str(), static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    std::string result(static_cast<std::size_t>(length), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.c_str(), static_cast<int>(value.size()), result.data(), length, nullptr, nullptr);
    return result;
}

} // namespace

core::KeyboardLayout WindowsKeyboardLayoutMapper::detectLayout() const
{
    const auto name = layoutName();
    if (name == "0000040C" || name == "0000080C" || name == "0000100C") {
        return keyboard_mapper::StandardKeyboardLayouts::azertyFullSize();
    }
    if (name == "00010409") {
        return keyboard_mapper::StandardKeyboardLayouts::dvorakFullSize();
    }
    return keyboard_mapper::StandardKeyboardLayouts::qwertyFullSize();
}

std::string WindowsKeyboardLayoutMapper::keyName(const core::KeyIdentity& key) const
{
    const auto layout = GetKeyboardLayout(0);
    const auto scanCode = key.scanCode != 0
        ? static_cast<UINT>(key.scanCode)
        : MapVirtualKeyExW(static_cast<UINT>(key.virtualKey), MAPVK_VK_TO_VSC_EX, layout);

    std::array<wchar_t, 64> buffer {};
    const auto lparam = static_cast<LONG>(scanCode << 16U);
    if (GetKeyNameTextW(lparam, buffer.data(), static_cast<int>(buffer.size())) > 0) {
        return wideToUtf8(buffer.data());
    }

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

std::string WindowsKeyboardLayoutMapper::layoutName() const
{
    wchar_t name[KL_NAMELENGTH] {};
    if (GetKeyboardLayoutNameW(name) == 0) {
        return "Unknown";
    }
    return wideToUtf8(name);
}

} // namespace keyscope::platform::windows
