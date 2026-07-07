#pragma once

#include "keyscope/core/IKeyboardLayoutMapper.hpp"

namespace keyscope::platform::windows {

class WindowsKeyboardLayoutMapper final : public core::IKeyboardLayoutMapper {
public:
    [[nodiscard]] core::KeyboardLayout detectLayout() const override;
    [[nodiscard]] std::string keyName(const core::KeyIdentity& key) const override;

private:
    [[nodiscard]] std::string layoutName() const;
};

} // namespace keyscope::platform::windows
