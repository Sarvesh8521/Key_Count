#include "keyscope/keyboard_mapper/StandardKeyboardLayouts.hpp"

#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

namespace keyscope::keyboard_mapper {
namespace {

using core::KeyboardLayout;
using core::LayoutFamily;
using core::VisualKey;

constexpr int vk(char c) noexcept
{
    return static_cast<int>(c);
}

void addRow(KeyboardLayout& layout, int row, const std::vector<std::pair<std::string, double>>& labels)
{
    double x = 0.0;
    for (const auto& [label, width] : labels) {
        int code = 0;
        if (label.size() == 1) {
            code = vk(label[0]);
        }
        layout.keys.push_back(VisualKey {
            .virtualKey = code,
            .scanCode = 0,
            .label = label,
            .row = row,
            .x = x,
            .width = width,
            .height = 1.0,
        });
        x += width;
    }
}

[[nodiscard]] std::string one(const char* value, int index)
{
    return std::string(1, value[index]);
}

KeyboardLayout buildNamedLayout(std::string name, LayoutFamily family, const char* row1, const char* row2, const char* row3)
{
    KeyboardLayout layout;
    layout.name = std::move(name);
    layout.family = family;

    addRow(layout, 0, {
        { "Esc", 1.0 }, { "F1", 1.0 }, { "F2", 1.0 }, { "F3", 1.0 }, { "F4", 1.0 },
        { "F5", 1.0 }, { "F6", 1.0 }, { "F7", 1.0 }, { "F8", 1.0 },
        { "F9", 1.0 }, { "F10", 1.0 }, { "F11", 1.0 }, { "F12", 1.0 },
    });
    addRow(layout, 1, {
        { "`", 1.0 }, { "1", 1.0 }, { "2", 1.0 }, { "3", 1.0 }, { "4", 1.0 }, { "5", 1.0 },
        { "6", 1.0 }, { "7", 1.0 }, { "8", 1.0 }, { "9", 1.0 }, { "0", 1.0 }, { "-", 1.0 },
        { "=", 1.0 }, { "Backspace", 2.0 },
    });

    std::vector<std::pair<std::string, double>> homeRow = {
        { "Caps", 1.75 }, { one(row2, 0), 1.0 }, { one(row2, 1), 1.0 }, { one(row2, 2), 1.0 },
        { one(row2, 3), 1.0 }, { one(row2, 4), 1.0 }, { one(row2, 5), 1.0 }, { one(row2, 6), 1.0 },
        { one(row2, 7), 1.0 }, { one(row2, 8), 1.0 }, { one(row2, 9), 1.0 }, { ";", 1.0 },
        { "'", 1.0 }, { "Enter", 2.25 },
    };

    addRow(layout, 2, {
        { "Tab", 1.5 }, { one(row1, 0), 1.0 }, { one(row1, 1), 1.0 }, { one(row1, 2), 1.0 },
        { one(row1, 3), 1.0 }, { one(row1, 4), 1.0 }, { one(row1, 5), 1.0 }, { one(row1, 6), 1.0 },
        { one(row1, 7), 1.0 }, { one(row1, 8), 1.0 }, { one(row1, 9), 1.0 }, { "[", 1.0 },
        { "]", 1.0 }, { "\\", 1.5 },
    });
    addRow(layout, 3, homeRow);
    addRow(layout, 4, {
        { "Shift", 2.25 }, { one(row3, 0), 1.0 }, { one(row3, 1), 1.0 }, { one(row3, 2), 1.0 },
        { one(row3, 3), 1.0 }, { one(row3, 4), 1.0 }, { one(row3, 5), 1.0 }, { one(row3, 6), 1.0 },
        { one(row3, 7), 1.0 }, { one(row3, 8), 1.0 }, { one(row3, 9), 1.0 }, { "Shift", 2.75 },
    });
    addRow(layout, 5, {
        { "Ctrl", 1.25 }, { "Win", 1.25 }, { "Alt", 1.25 }, { "Space", 6.25 },
        { "Alt", 1.25 }, { "Fn", 1.25 }, { "Menu", 1.25 }, { "Ctrl", 1.25 },
    });

    return layout;
}

} // namespace

core::KeyboardLayout StandardKeyboardLayouts::qwertyFullSize()
{
    return buildNamedLayout("QWERTY", LayoutFamily::Qwerty, "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM,./");
}

core::KeyboardLayout StandardKeyboardLayouts::azertyFullSize()
{
    return buildNamedLayout("AZERTY", LayoutFamily::Azerty, "AZERTYUIOP", "QSDFGHJKLM", "WXCVBN,;:!");
}

core::KeyboardLayout StandardKeyboardLayouts::dvorakFullSize()
{
    return buildNamedLayout("DVORAK", LayoutFamily::Dvorak, "',.PYFGCRL", "AOEUIDHTNS", ";QJKXBMWVZ");
}

} // namespace keyscope::keyboard_mapper
