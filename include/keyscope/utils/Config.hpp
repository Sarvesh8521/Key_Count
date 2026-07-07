#pragma once

#include <chrono>
#include <filesystem>
#include <string>

namespace keyscope::utils {

struct AppConfig {
    std::filesystem::path databasePath;
    std::filesystem::path logPath;
    std::chrono::milliseconds analyticsFlushInterval { 2000 };
    bool startMinimized = false;
    bool enableTray = true;
};

class ConfigLoader {
public:
    [[nodiscard]] static AppConfig loadOrCreate(const std::filesystem::path& configPath);
};

} // namespace keyscope::utils
