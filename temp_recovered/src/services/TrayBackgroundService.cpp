#include "keyscope/services/TrayBackgroundService.hpp"

#include <QApplication>
#include <QIcon>
#include <QStyle>

namespace keyscope::services {

TrayBackgroundService::TrayBackgroundService(QObject* parent)
    : QObject(parent)
    , trayIcon_(std::make_unique<QSystemTrayIcon>())
    , menu_(std::make_unique<QMenu>())
{
    trayIcon_->setIcon(QIcon(":/icons/keyscope.svg"));
    trayIcon_->setToolTip("KeyScope");

    auto* showAction = menu_->addAction("Show KeyScope");
    auto* quitAction = menu_->addAction("Quit");
    trayIcon_->setContextMenu(menu_.get());

    connect(showAction, &QAction::triggered, this, [this] {
        if (showWindowCallback_) {
            showWindowCallback_();
        }
    });
    connect(quitAction, &QAction::triggered, this, [this] {
        if (quitCallback_) {
            quitCallback_();
        }
    });
    connect(trayIcon_.get(), &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger && showWindowCallback_) {
            showWindowCallback_();
        }
    });
}

void TrayBackgroundService::setShowWindowCallback(std::function<void()> callback)
{
    showWindowCallback_ = std::move(callback);
}

void TrayBackgroundService::setQuitCallback(std::function<void()> callback)
{
    quitCallback_ = std::move(callback);
}

void TrayBackgroundService::show()
{
    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        trayIcon_->show();
    }
}

} // namespace keyscope::services
