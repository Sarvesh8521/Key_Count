#include "keyscope/database/DatabaseManager.hpp"
#include "keyscope/database/SQLiteKeyStatsRepository.hpp"
#include "keyscope/platform/IPlatformServices.hpp"
#include "keyscope/services/ApplicationController.hpp"
#include "keyscope/services/TrayBackgroundService.hpp"
#include "keyscope/ui/MainWindow.hpp"
#include "keyscope/utils/Config.hpp"
#include "keyscope/utils/Logger.hpp"

#include <QApplication>
#include <QIcon>
#include <QMessageBox>
#include <QStandardPaths>

#include <filesystem>
#include <memory>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("KeyScope");
    QApplication::setOrganizationName("KeyScope");
    QApplication::setQuitOnLastWindowClosed(false);
    QApplication::setWindowIcon(QIcon(":/icons/keyscope.svg"));

    try {
        const auto configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation).toStdString();
        const auto configPath = std::filesystem::path(configDir) / "config.json";
        auto config = keyscope::utils::ConfigLoader::loadOrCreate(configPath);
        for (const auto& argument : app.arguments()) {
            if (argument == "--background") {
                config.startMinimized = true;
            }
        }
        keyscope::utils::Logger::initialize(config.logPath);

        auto repository = std::make_shared<keyscope::database::SQLiteKeyStatsRepository>(
            keyscope::database::DatabaseManager(config.databasePath));
        auto controller = std::make_shared<keyscope::services::ApplicationController>(
            config,
            keyscope::platform::createPlatformServices(),
            repository);
        controller->start();

        keyscope::ui::MainWindow window(controller);
        keyscope::services::TrayBackgroundService tray;
        tray.setShowWindowCallback([&window] {
            window.show();
            window.raise();
            window.activateWindow();
        });
        tray.setQuitCallback([&] {
            controller->stop();
            QApplication::quit();
        });
        tray.show();

        if (!config.startMinimized) {
            window.show();
        }

        const auto result = QApplication::exec();
        controller->stop();
        return result;
    } catch (const std::exception& ex) {
        keyscope::utils::Logger::instance()->critical("Startup failed: {}", ex.what());
        QMessageBox::critical(nullptr, "KeyScope", QString("Startup failed:\n%1").arg(ex.what()));
        return 1;
    }
}
