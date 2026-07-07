#pragma once

#include "keyscope/core/IKeyboardLayoutMapper.hpp"

namespace keyscope::keyboard_mapper {

class GenericKeyboardLayoutMapper final : public core::IKeyboardLayoutMapper {
public:
    [[nodiscard]] core::KeyboardLayout detectLayout() const override;
    [[nodiscard]] std::string keyName(const core::KeyIdentity& key) const override;
};

} // namespace keyscope::keyboard_mapper
