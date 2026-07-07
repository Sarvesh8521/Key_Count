#include "keyscope/utils/Config.hpp"

#include <nlohmann/json.hpp>

#include <cstdlib>
#include <fstream>

namespace keyscope::utils {
namespace {

[[nodiscard]] std::filesystem::path defaultDataDirectory()
{
#if defined(_WIN32)
    if (const char* appData = std::getenv("LOCALAPPDATA")) {
        return std::filesystem::path(appData) / "KeyScope";
    }
#endif
    return std::filesystem::current_path() / ".keyscope";
}

} // namespace

AppConfig ConfigLoader::loadOrCreate(const std::filesystem::path& configPath)
{
    auto dataDir = defaultDataDirectory();
    std::filesystem::create_directories(dataDir);

    AppConfig config {
        .databasePath = dataDir / "keyscope.sqlite3",
        .logPath = dataDir / "keyscope.log",
        .analyticsFlushInterval = std::chrono::milliseconds(2000),
        .startMinimized = false,
        .enableTray = true,
    };

    if (std::filesystem::exists(configPath)) {
        std::ifstream input(configPath);
        const auto json = nlohmann::json::parse(input, nullptr, false);
        if (!json.is_discarded()) {
            config.databasePath = json.value("databasePath", config.databasePath.string());
            config.logPath = json.value("logPath", config.logPath.string());
            config.analyticsFlushInterval = std::chrono::milliseconds(json.value("analyticsFlushIntervalMs", 2000));
            config.startMinimized = json.value("startMinimized", false);
            config.enableTray = json.value("enableTray", true);
            return config;
        }
    }

    if (!configPath.parent_path().empty()) {
        std::filesystem::create_directories(configPath.parent_path());
    }
    nlohmann::json json {
        { "databasePath", config.databasePath.string() },
        { "logPath", config.logPath.string() },
        { "analyticsFlushIntervalMs", config.analyticsFlushInterval.count() },
        { "startMinimized", config.startMinimized },
        { "enableTray", config.enableTray },
    };

    std::ofstream output(configPath);
    output << json.dump(4);
    return config;
}

} // namespace keyscope::utils
