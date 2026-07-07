#pragma once

#include <QAction>
#include <QMenu>
#include <QObject>
#include <QSystemTrayIcon>

#include <functional>
#include <memory>

namespace keyscope::services {

class TrayBackgroundService final : public QObject {
    Q_OBJECT

public:
    explicit TrayBackgroundService(QObject* parent = nullptr);

    void setShowWindowCallback(std::function<void()> callback);
    void setQuitCallback(std::function<void()> callback);
    void show();

private:
    std::function<void()> showWindowCallback_;
    std::function<void()> quitCallback_;
    std::unique_ptr<QSystemTrayIcon> trayIcon_;
    std::unique_ptr<QMenu> menu_;
};

} // namespace keyscope::services
