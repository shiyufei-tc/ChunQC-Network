#pragma once

#include <memory>
#include <spdlog/spdlog.h>

namespace proxy::logger {

extern std::shared_ptr<spdlog::logger> logger_log;
extern std::shared_ptr<spdlog::logger> server_log;
extern std::shared_ptr<spdlog::logger> listener_log;
extern std::shared_ptr<spdlog::logger> connector_log;
extern std::shared_ptr<spdlog::logger> relay_log;
extern std::shared_ptr<spdlog::logger> session_log;
extern std::shared_ptr<spdlog::logger> app_log;

void Init_Logger();
void Shutdown_Logger();
void Log_Exception(const std::shared_ptr<spdlog::logger> &logger,std::exception_ptr ep);

} // namespace proxy::logger
