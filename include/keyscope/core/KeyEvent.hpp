#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>

namespace keyscope::core {

enum class KeyState {
    Pressed,
    Released,
};

struct KeyIdentity {
    std::int32_t virtualKey = 0;
    std::int32_t scanCode = 0;

    [[nodiscard]] friend bool operator==(const KeyIdentity& lhs, const KeyIdentity& rhs) noexcept
    {
        return lhs.virtualKey == rhs.virtualKey && lhs.scanCode == rhs.scanCode;
    }
};

struct KeyIdentityHash {
    [[nodiscard]] std::size_t operator()(const KeyIdentity& key) const noexcept
    {
        const auto vk = static_cast<std::uint32_t>(key.virtualKey);
        const auto sc = static_cast<std::uint32_t>(key.scanCode);
        return (static_cast<std::size_t>(vk) << 32U) ^ static_cast<std::size_t>(sc);
    }
};

struct KeyEvent {
    std::optional<std::int64_t> keyboardDatabaseId;
    std::string deviceName;
    std::int32_t virtualKey = 0;
    std::int32_t scanCode = 0;
    KeyState state = KeyState::Pressed;
    std::chrono::system_clock::time_point timestamp = std::chrono::system_clock::now();
    bool injected = false;
};

} // namespace keyscope::core
