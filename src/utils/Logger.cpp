#include "keyscope/utils/Logger.hpp"

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <mutex>
#include <vector>

namespace keyscope::utils {
namespace {

std::shared_ptr<spdlog::logger> gLogger;
std::once_flag gInitFlag;

} // namespace

void Logger::initialize(const std::filesystem::path& logPath)
{
    std::call_once(gInitFlag, [&] {
        std::vector<spdlog::sink_ptr> sinks;
        sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
        if (!logPath.empty()) {
            if (!logPath.parent_path().empty()) {
                std::filesystem::create_directories(logPath.parent_path());
            }
            sinks.push_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>(logPath.string(), true));
        }
        gLogger = std::make_shared<spdlog::logger>("keyscope", sinks.begin(), sinks.end());
        gLogger->set_level(spdlog::level::info);
        gLogger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [%t] %v");
        spdlog::set_default_logger(gLogger);
    });
}

std::shared_ptr<spdlog::logger> Logger::instance()
{
    initialize();
    return gLogger;
}

} // namespace keyscope::utils
