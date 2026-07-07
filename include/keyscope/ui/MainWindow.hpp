#pragma once

#include "keyscope/services/ApplicationController.hpp"
#include "keyscope/ui/KeyboardWidget.hpp"

#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QMainWindow>
#include <QTableWidget>
#include <QTimer>

#include <memory>

namespace keyscope::ui {

class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(std::shared_ptr<services::ApplicationController> controller, QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void buildUi();
    void refreshDevices();
    void refreshStats();
    [[nodiscard]] qlonglong selectedKeyboardId() const;

    std::shared_ptr<services::ApplicationController> controller_;
    KeyboardWidget* keyboardWidget_ = nullptr;
    QComboBox* deviceSelector_ = nullptr;
    QLabel* totalPressesLabel_ = nullptr;
    QLabel* activeDeviceLabel_ = nullptr;
    QTableWidget* statsTable_ = nullptr;
    QCheckBox* autoStartToggle_ = nullptr;
    QTimer refreshTimer_;
};

} // namespace keyscope::ui
