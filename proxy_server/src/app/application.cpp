#include "app/application.hpp"
#include "logger/logger.hpp"
#include <cstdint>
#include <spdlog/cfg/argv.h>

namespace proxy::app {
using namespace proxy::logger;

void Application::Init_All(int argc, char **argv) {

  Init_Logger();
  app_log->debug("Logger initialized");
  spdlog::cfg::load_argv_levels(argc, argv);
  app_log->debug(
      "Log level has been set according to the command-line configuration");

  // 补齐
  uint16_t port;
  server_.emplace(port);
}

void Application::Close_All() {

  server_->Reset();
  app_log->info("Server closed successfully");

  app_log->debug("Log closing");
  Shutdown_Logger();
}

void Application::Run(int argc, char **argv) {
  Init_All(argc, argv);
  server_->Run();
}
void Application::Close() { Close_All(); }
} // namespace proxy::app
