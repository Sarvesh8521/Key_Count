#include "keyscope/ui/MainWindow.hpp"

#include <QCloseEvent>
#include <QAbstractItemView>
#include <QCoreApplication>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QSignalBlocker>
#include <QSplitter>
#include <QVBoxLayout>
#include <QVariant>

#include <algorithm>
#include <exception>

namespace keyscope::ui {

MainWindow::MainWindow(std::shared_ptr<services::ApplicationController> controller, QWidget* parent)
    : QMainWindow(parent)
    , controller_(std::move(controller))
{
    buildUi();
    refreshDevices();
    refreshStats();
    connect(&refreshTimer_, &QTimer::timeout, this, [this] { refreshStats(); });
    refreshTimer_.start(120);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    hide();
    event->ignore();
}

void MainWindow::buildUi()
{
    setWindowTitle("KeyScope");
    resize(1120, 720);

    auto* root = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(root);
    rootLayout->setContentsMargins(18, 18, 18, 18);
    rootLayout->setSpacing(14);

    auto* topBar = new QWidget(root);
    auto* topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(0, 0, 0, 0);
    topLayout->setSpacing(12);

    auto* title = new QLabel("KeyScope", topBar);
    auto titleFont = title->font();
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    title->setFont(titleFont);
    title->setStyleSheet("color: #f2f5f8;");

    deviceSelector_ = new QComboBox(topBar);
    deviceSelector_->setMinimumWidth(320);
    activeDeviceLabel_ = new QLabel(topBar);
    activeDeviceLabel_->setStyleSheet("color: #aeb7c6;");
    totalPressesLabel_ = new QLabel("0 presses", topBar);
    totalPressesLabel_->setStyleSheet("color: #dce3ed; font-weight: 600;");

    auto* heatmapToggle = new QCheckBox("Heatmap", topBar);
    heatmapToggle->setChecked(true);
    autoStartToggle_ = new QCheckBox("Start at login", topBar);
    autoStartToggle_->setChecked(controller_->autoStartEnabled());

    topLayout->addWidget(title);
    topLayout->addStretch(1);
    topLayout->addWidget(deviceSelector_);
    topLayout->addWidget(activeDeviceLabel_);
    topLayout->addWidget(totalPressesLabel_);
    topLayout->addWidget(heatmapToggle);
    topLayout->addWidget(autoStartToggle_);

    keyboardWidget_ = new KeyboardWidget(root);
    keyboardWidget_->setKeyboardLayout(controller_->layout());

    statsTable_ = new QTableWidget(root);
    statsTable_->setColumnCount(4);
    statsTable_->setHorizontalHeaderLabels({ "Key", "Scan", "Session", "Total" });
    statsTable_->verticalHeader()->hide();
    statsTable_->horizontalHeader()->setStretchLastSection(true);
    statsTable_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    statsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    statsTable_->setSelectionMode(QAbstractItemView::NoSelection);
    statsTable_->setAlternatingRowColors(true);
    statsTable_->setMinimumWidth(300);

    auto* splitter = new QSplitter(Qt::Horizontal, root);
    splitter->addWidget(keyboardWidget_);
    splitter->addWidget(statsTable_);
    splitter->setStretchFactor(0, 4);
    splitter->setStretchFactor(1, 1);

    rootLayout->addWidget(topBar);
    rootLayout->addWidget(splitter, 1);
    setCentralWidget(root);

    setStyleSheet(R"css(
        QMainWindow, QWidget { background: #121418; color: #eef3f8; }
        QComboBox, QTableWidget {
            background: #1d222b;
            border: 1px solid #303848;
            border-radius: 6px;
            color: #eef3f8;
            padding: 6px;
        }
        QHeaderView::section {
            background: #252c37;
            color: #d9e0ea;
            border: none;
            padding: 8px;
        }
        QTableWidget {
            gridline-color: #2d3542;
            alternate-background-color: #171b22;
        }
        QCheckBox { color: #d8e0ea; spacing: 8px; }
    )css");

    connect(heatmapToggle, &QCheckBox::toggled, keyboardWidget_, &KeyboardWidget::setHeatmapEnabled);
    connect(deviceSelector_, qOverload<int>(&QComboBox::currentIndexChanged), this, [this] { refreshStats(); });
    connect(autoStartToggle_, &QCheckBox::toggled, this, [this](bool checked) {
        try {
            controller_->setAutoStartEnabled(checked, QCoreApplication::applicationFilePath().toStdString());
        } catch (const std::exception& ex) {
            const QSignalBlocker blocker(autoStartToggle_);
            autoStartToggle_->setChecked(!checked);
            QMessageBox::warning(this, "KeyScope", QString("Unable to update startup setting:\n%1").arg(ex.what()));
        }
    });
}

void MainWindow::refreshDevices()
{
    const auto devices = controller_->devices();
    deviceSelector_->clear();
    for (const auto& device : devices) {
        deviceSelector_->addItem(QString::fromStdString(device.deviceName), QVariant::fromValue<qlonglong>(device.databaseId));
    }

    if (!devices.empty()) {
        activeDeviceLabel_->setText(QString::fromStdString(devices.front().layoutName));
    }
}

void MainWindow::refreshStats()
{
    auto snapshot = controller_->snapshot();
    const auto keyboardId = selectedKeyboardId();
    if (keyboardId > 0) {
        std::erase_if(snapshot.keys, [keyboardId](const auto& stats) {
            return stats.keyboardId != keyboardId;
        });
        snapshot.totalPresses = 0;
        for (const auto& stats : snapshot.keys) {
            snapshot.totalPresses += stats.pressCount;
        }

        const auto devices = controller_->devices();
        const auto deviceIt = std::find_if(devices.begin(), devices.end(), [keyboardId](const auto& device) {
            return device.databaseId == keyboardId;
        });
        if (deviceIt != devices.end()) {
            activeDeviceLabel_->setText(QString::fromStdString(deviceIt->layoutName));
        }
    }

    keyboardWidget_->setStats(snapshot);
    totalPressesLabel_->setText(QString("%1 presses").arg(snapshot.totalPresses));

    const auto rows = std::min<int>(12, static_cast<int>(snapshot.keys.size()));
    statsTable_->setRowCount(rows);
    for (int row = 0; row < rows; ++row) {
        const auto& stat = snapshot.keys[static_cast<std::size_t>(row)];
        statsTable_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(stat.keyName)));
        statsTable_->setItem(row, 1, new QTableWidgetItem(QString::number(stat.key.scanCode)));
        statsTable_->setItem(row, 2, new QTableWidgetItem(QString::number(stat.sessionPressCount)));
        statsTable_->setItem(row, 3, new QTableWidgetItem(QString::number(stat.pressCount)));
    }
}

qlonglong MainWindow::selectedKeyboardId() const
{
    return deviceSelector_->currentData().toLongLong();
}

} // namespace keyscope::ui
