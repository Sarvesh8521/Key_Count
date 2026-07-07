#pragma once

#include <filesystem>
#include <memory>
#include <spdlog/logger.h>

namespace keyscope::utils {

class Logger {
public:
    static void initialize(const std::filesystem::path& logPath = {});
    static std::shared_ptr<spdlog::logger> instance();

private:
    Logger() = default;
};

} // namespace keyscope::utils
