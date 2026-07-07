#pragma once

#include "keyscope/core/KeyStats.hpp"
#include "keyscope/core/KeyboardLayout.hpp"

#include <QWidget>

#include <unordered_map>

namespace keyscope::ui {

class KeyboardWidget final : public QWidget {
public:
    explicit KeyboardWidget(QWidget* parent = nullptr);

    void setKeyboardLayout(core::KeyboardLayout layout);
    void setStats(core::KeyStatsSnapshot snapshot);
    void setHeatmapEnabled(bool enabled);

protected:
    void paintEvent(QPaintEvent* event) override;
    QSize minimumSizeHint() const override;

private:
    [[nodiscard]] std::uint64_t countFor(const core::VisualKey& key) const;
    [[nodiscard]] bool activeFor(const core::VisualKey& key) const;
    [[nodiscard]] QRectF keyRect(const core::VisualKey& key, double unit, double gap, double top, double left) const;

    core::KeyboardLayout layout_;
    core::KeyStatsSnapshot snapshot_;
    bool heatmapEnabled_ = true;
};

} // namespace keyscope::ui
