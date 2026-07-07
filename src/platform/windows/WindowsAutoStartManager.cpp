#include "keyscope/platform/windows/WindowsAutoStartManager.hpp"
#include "keyscope/utils/Error.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <string>

namespace keyscope::platform::windows {
namespace {

constexpr wchar_t kRunKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr wchar_t kValueName[] = L"KeyScope";

class RegistryKey {
public:
    explicit RegistryKey(HKEY key)
        : key_(key)
    {
    }

    ~RegistryKey()
    {
        if (key_ != nullptr) {
            RegCloseKey(key_);
        }
    }

    RegistryKey(const RegistryKey&) = delete;
    RegistryKey& operator=(const RegistryKey&) = delete;

    [[nodiscard]] HKEY get() const noexcept { return key_; }

private:
    HKEY key_ = nullptr;
};

[[nodiscard]] RegistryKey openRunKey(REGSAM access)
{
    HKEY key = nullptr;
    const auto result = RegCreateKeyExW(HKEY_CURRENT_USER, kRunKey, 0, nullptr, 0, access, nullptr, &key, nullptr);
    if (result != ERROR_SUCCESS) {
        throw utils::PlatformError("RegCreateKeyExW(HKCU Run)", result);
    }
    return RegistryKey(key);
}

[[nodiscard]] std::wstring quotedPath(const std::filesystem::path& path)
{
    return L"\"" + path.wstring() + L"\" --background";
}

} // namespace

bool WindowsAutoStartManager::isEnabled() const
{
    const auto key = openRunKey(KEY_QUERY_VALUE);
    DWORD type = 0;
    DWORD size = 0;
    const auto result = RegQueryValueExW(key.get(), kValueName, nullptr, &type, nullptr, &size);
    return result == ERROR_SUCCESS && type == REG_SZ && size > 0;
}

void WindowsAutoStartManager::setEnabled(const bool enabled, const std::filesystem::path& executablePath)
{
    const auto key = openRunKey(KEY_SET_VALUE);
    if (!enabled) {
        const auto result = RegDeleteValueW(key.get(), kValueName);
        if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND) {
            throw utils::PlatformError("RegDeleteValueW(KeyScope)", result);
        }
        return;
    }

    const auto command = quotedPath(executablePath);
    const auto bytes = static_cast<DWORD>((command.size() + 1) * sizeof(wchar_t));
    const auto result = RegSetValueExW(
        key.get(),
        kValueName,
        0,
        REG_SZ,
        reinterpret_cast<const BYTE*>(command.c_str()),
        bytes);
    if (result != ERROR_SUCCESS) {
        throw utils::PlatformError("RegSetValueExW(KeyScope)", result);
    }
}

} // namespace keyscope::platform::windows
