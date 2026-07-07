#include "keyscope/platform/windows/WindowsKeyboardDeviceProvider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <algorithm>
#include <regex>
#include <string>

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

[[nodiscard]] std::string currentLayoutName()
{
    wchar_t name[KL_NAMELENGTH] {};
    if (GetKeyboardLayoutNameW(name) == 0) {
        return "Unknown";
    }
    return wideToUtf8(name);
}

[[nodiscard]] std::string parseHardwareId(const std::string& devicePath, const char* token)
{
    const std::regex pattern(std::string(token) + "_([0-9A-Fa-f]{4})");
    std::smatch match;
    if (std::regex_search(devicePath, match, pattern) && match.size() > 1) {
        return match[1].str();
    }
    return {};
}

[[nodiscard]] std::wstring rawInputDeviceName(HANDLE handle)
{
    UINT size = 0;
    if (GetRawInputDeviceInfoW(handle, RIDI_DEVICENAME, nullptr, &size) != 0 || size == 0) {
        return {};
    }
    std::wstring name(size, L'\0');
    if (GetRawInputDeviceInfoW(handle, RIDI_DEVICENAME, name.data(), &size) == static_cast<UINT>(-1)) {
        return {};
    }
    while (!name.empty() && name.back() == L'\0') {
        name.pop_back();
    }
    return name;
}

[[nodiscard]] RID_DEVICE_INFO rawInputDeviceInfo(HANDLE handle)
{
    RID_DEVICE_INFO info {};
    info.cbSize = sizeof(RID_DEVICE_INFO);
    UINT size = sizeof(RID_DEVICE_INFO);
    if (GetRawInputDeviceInfoW(handle, RIDI_DEVICEINFO, &info, &size) == static_cast<UINT>(-1)) {
        return {};
    }
    return info;
}

[[nodiscard]] core::KeyboardFormFactor classifyFormFactor(const RID_DEVICE_INFO& info)
{
    if (info.dwType != RIM_TYPEKEYBOARD) {
        return core::KeyboardFormFactor::Unknown;
    }

    const auto keyCount = info.keyboard.dwNumberOfKeysTotal;
    if (keyCount >= 100) {
        return core::KeyboardFormFactor::FullSize;
    }
    if (keyCount >= 84) {
        return core::KeyboardFormFactor::TenKeyLess;
    }
    if (keyCount > 0 && keyCount <= 70) {
        return core::KeyboardFormFactor::SixtyPercent;
    }
    if (keyCount > 0) {
        return core::KeyboardFormFactor::LaptopCompact;
    }
    return core::KeyboardFormFactor::Unknown;
}

} // namespace

std::vector<core::KeyboardDevice> WindowsKeyboardDeviceProvider::detectKeyboards()
{
    UINT deviceCount = 0;
    if (GetRawInputDeviceList(nullptr, &deviceCount, sizeof(RAWINPUTDEVICELIST)) != 0 || deviceCount == 0) {
        return {};
    }

    std::vector<RAWINPUTDEVICELIST> devices(deviceCount);
    if (GetRawInputDeviceList(devices.data(), &deviceCount, sizeof(RAWINPUTDEVICELIST)) == static_cast<UINT>(-1)) {
        return {};
    }

    std::vector<core::KeyboardDevice> keyboards;
    const auto layout = currentLayoutName();
    for (const auto& item : devices) {
        if (item.dwType != RIM_TYPEKEYBOARD) {
            continue;
        }

        auto wideName = rawInputDeviceName(item.hDevice);
        const auto info = rawInputDeviceInfo(item.hDevice);
        auto deviceName = wideToUtf8(wideName);
        if (deviceName.empty()) {
            deviceName = "Keyboard";
        }

        core::KeyboardDevice keyboard;
        keyboard.deviceName = deviceName;
        keyboard.devicePath = deviceName;
        keyboard.vendorId = parseHardwareId(deviceName, "VID");
        keyboard.productId = parseHardwareId(deviceName, "PID");
        keyboard.layoutName = layout;
        keyboard.formFactor = classifyFormFactor(info);
        keyboard.external = !keyboard.vendorId.empty();
        keyboard.present = true;
        keyboards.push_back(std::move(keyboard));
    }

    if (keyboards.empty()) {
        keyboards.push_back(core::KeyboardDevice {
            .deviceName = "Default Keyboard",
            .layoutName = layout,
            .present = true,
        });
    }

    return keyboards;
}

} // namespace keyscope::platform::windows
