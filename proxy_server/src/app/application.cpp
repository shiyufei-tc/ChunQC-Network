#include "app/application.hpp"
#include "logger/logger.hpp"
#include <spdlog/cfg/argv.h>

namespace proxy::app {
using namespace proxy::logger;

void Application::Init_All(int argc, char **argv) {

  Init_Logger();
  app_log->info("Logger initialized");
  spdlog::cfg::load_argv_levels(argc, argv);
  app_log->info(
      "Log level has been set according to the command-line configuration");
}

void Application::Close_All(){



  app_log->info("Log closing");
  Shutdown_Logger();
}

void Application::Run(int argc, char **argv) { Init_All(argc, argv); }
void Application::Close(){Close_All();}
} // namespace proxy::app
