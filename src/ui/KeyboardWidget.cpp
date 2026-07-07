#include "keyscope/ui/KeyboardWidget.hpp"

#include <QPainter>
#include <QPaintEvent>

#include <algorithm>
#include <chrono>
#include <cmath>

namespace keyscope::ui {
namespace {

[[nodiscard]] QColor heatColor(const double normalized)
{
    const auto clamped = std::clamp(normalized, 0.0, 1.0);
    const auto red = static_cast<int>(70 + clamped * 185);
    const auto green = static_cast<int>(90 + (1.0 - std::abs(clamped - 0.35)) * 90);
    const auto blue = static_cast<int>(120 - clamped * 80);
    return QColor(red, green, std::max(35, blue));
}

} // namespace

KeyboardWidget::KeyboardWidget(QWidget* parent)
    : QWidget(parent)
{
    setAutoFillBackground(false);
    setMinimumHeight(360);
}

void KeyboardWidget::setKeyboardLayout(core::KeyboardLayout layout)
{
    layout_ = std::move(layout);
    update();
}

void KeyboardWidget::setStats(core::KeyStatsSnapshot snapshot)
{
    snapshot_ = std::move(snapshot);
    update();
}

void KeyboardWidget::setHeatmapEnabled(const bool enabled)
{
    heatmapEnabled_ = enabled;
    update();
}

QSize KeyboardWidget::minimumSizeHint() const
{
    return { 720, 360 };
}

void KeyboardWidget::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor(18, 20, 24));

    if (layout_.keys.empty()) {
        painter.setPen(QColor(180, 186, 196));
        painter.drawText(rect(), Qt::AlignCenter, "No keyboard layout detected");
        return;
    }

    const auto maxRow = std::max_element(layout_.keys.begin(), layout_.keys.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.row < rhs.row;
    })->row;

    double maxUnits = 0.0;
    for (int row = 0; row <= maxRow; ++row) {
        double rowUnits = 0.0;
        for (const auto& key : layout_.keys) {
            if (key.row == row) {
                rowUnits = std::max(rowUnits, key.x + key.width);
            }
        }
        maxUnits = std::max(maxUnits, rowUnits);
    }

    const auto gap = std::max(6.0, width() * 0.006);
    const auto availableWidth = static_cast<double>(width()) - 48.0;
    const auto availableHeight = static_cast<double>(height()) - 48.0;
    const auto unitByWidth = (availableWidth - gap * maxUnits) / maxUnits;
    const auto unitByHeight = (availableHeight - gap * (maxRow + 1)) / static_cast<double>(maxRow + 1);
    const auto unit = std::max(34.0, std::min(unitByWidth, unitByHeight));
    const auto left = (static_cast<double>(width()) - (unit * maxUnits + gap * (maxUnits - 1.0))) / 2.0;
    const auto top = (static_cast<double>(height()) - (unit * (maxRow + 1) + gap * maxRow)) / 2.0;

    const auto maxCountIt = std::max_element(snapshot_.keys.begin(), snapshot_.keys.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.pressCount < rhs.pressCount;
    });
    const auto maxCount = maxCountIt != snapshot_.keys.end() ? std::max<std::uint64_t>(1, maxCountIt->pressCount) : 1;

    for (const auto& key : layout_.keys) {
        const auto keyRectangle = keyRect(key, unit, gap, top, left);
        const auto count = countFor(key);
        QColor fill = QColor(36, 40, 48);
        if (heatmapEnabled_ && count > 0) {
            fill = heatColor(static_cast<double>(count) / static_cast<double>(maxCount));
        }
        if (activeFor(key)) {
            fill = fill.lighter(145);
        }

        painter.setPen(QPen(QColor(74, 82, 96), 1.0));
        painter.setBrush(fill);
        painter.drawRoundedRect(keyRectangle, 7.0, 7.0);

        painter.setPen(QColor(235, 238, 244));
        auto labelFont = painter.font();
        labelFont.setPointSizeF(std::clamp(unit * 0.18, 7.5, 12.5));
        labelFont.setBold(true);
        painter.setFont(labelFont);
        painter.drawText(keyRectangle.adjusted(6, 5, -6, -keyRectangle.height() * 0.34), Qt::AlignCenter, QString::fromStdString(key.label));

        if (count > 0) {
            auto countFont = painter.font();
            countFont.setPointSizeF(std::clamp(unit * 0.16, 7.0, 11.0));
            countFont.setBold(false);
            painter.setFont(countFont);
            painter.setPen(QColor(205, 211, 222));
            painter.drawText(keyRectangle.adjusted(6, keyRectangle.height() * 0.48, -6, -5), Qt::AlignCenter, QString::number(count));
        }
    }
}

std::uint64_t KeyboardWidget::countFor(const core::VisualKey& key) const
{
    std::uint64_t count = 0;
    for (const auto& stats : snapshot_.keys) {
        if ((key.virtualKey != 0 && stats.key.virtualKey == key.virtualKey) || stats.keyName == key.label) {
            count += stats.sessionPressCount > 0 ? stats.sessionPressCount : stats.pressCount;
        }
    }
    return count;
}

bool KeyboardWidget::activeFor(const core::VisualKey& key) const
{
    const auto now = std::chrono::system_clock::now();
    for (const auto& stats : snapshot_.keys) {
        if ((key.virtualKey != 0 && stats.key.virtualKey == key.virtualKey) || stats.keyName == key.label) {
            const auto age = now - stats.lastPressed;
            if (age >= std::chrono::milliseconds(0) && age < std::chrono::milliseconds(180)) {
                return true;
            }
        }
    }
    return false;
}

QRectF KeyboardWidget::keyRect(const core::VisualKey& key, const double unit, const double gap, const double top, const double left) const
{
    return {
        left + key.x * (unit + gap),
        top + static_cast<double>(key.row) * (unit + gap),
        unit * key.width + gap * (key.width - 1.0),
        unit * key.height,
    };
}

} // namespace keyscope::ui
