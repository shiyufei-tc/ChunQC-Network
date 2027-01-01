#include "logger/logger.hpp"

#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <boost/system/system_error.hpp>
#include <chrono>
#include <exception>
#include <filesystem>
#include <memory>
#include <system_error>

namespace proxy::logger {
std::shared_ptr<spdlog::logger> logger_log;
std::shared_ptr<spdlog::logger> server_log;
std::shared_ptr<spdlog::logger> listener_log;
std::shared_ptr<spdlog::logger> connector_log;
std::shared_ptr<spdlog::logger> relay_log;
std::shared_ptr<spdlog::logger> session_log;
std::shared_ptr<spdlog::logger> app_log;

void Init_Logger() {

  // 创建日志目录
  std::filesystem::create_directories("logs");

  // 创建Sink
  auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
  auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
      "logs/proxy.log", 10 * 1024 * 1024, 5);

  // 配置Sink
  console_sink->set_level(spdlog::level::trace);
  file_sink->set_level(spdlog::level::trace);
  spdlog::sinks_init_list sinks{console_sink, file_sink};

  // 创建各模块logger
  logger_log = std::make_shared<spdlog::logger>("logger", sinks);
  server_log = std::make_shared<spdlog::logger>("server", sinks);
  listener_log = std::make_shared<spdlog::logger>("inbound", sinks);
  connector_log = std::make_shared<spdlog::logger>("outbound", sinks);
  relay_log = std::make_shared<spdlog::logger>("relay", sinks);
  session_log = std::make_shared<spdlog::logger>("session", sinks);
  app_log = std::make_shared<spdlog::logger>("app", sinks);

  spdlog::register_logger(logger_log);
  spdlog::register_logger(server_log);
  spdlog::register_logger(listener_log);
  spdlog::register_logger(connector_log);
  spdlog::register_logger(relay_log);
  spdlog::register_logger(session_log);
  spdlog::register_logger(app_log);

  // 配置spdlog
  spdlog::set_level(spdlog::level::info);
  spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] "
                      "[%n] [%^%l%$] [thread:%t] %v");

  // 刷新策略
  spdlog::flush_on(spdlog::level::err);
  spdlog::flush_every(std::chrono::seconds(3));
}

void Shutdown_Logger() {

  // 刷新所有Logger
  spdlog::apply_all([](auto logger) { logger->flush(); });

  // 停止spdlog后刷新线程并清理注册表
  spdlog::shutdown();
  logger_log->debug("spdlog停止成功，并刷新了线程和清理了注册表");

  // 释放各个Logger
  server_log.reset();
  listener_log.reset();
  connector_log.reset();
  relay_log.reset();
  session_log.reset();
  app_log.reset();
  logger_log->debug("各个Logger释放成功");
}

void Log_Exception(const std::shared_ptr<spdlog::logger> &logger,
                   std::exception_ptr ep) {
  if (!ep)
    return;

  try {
    std::rethrow_exception(ep);
  } catch (boost::system::system_error &e) {
    logger->error("Boost System Error [category={}, code={}] {}",
                  e.code().category().name(), e.code().value(), e.what());
  } catch (std::system_error &e) {
    logger->error("System Error [category={}, code={}] {}",
                  e.code().category().name(), e.code().value(), e.what());
  } catch (std::exception &e) {
    logger->error("Exception {}", e.what());
  } catch (...) {
    logger->error("Unknow Exception");
  }
}

} // namespace proxy::logger
