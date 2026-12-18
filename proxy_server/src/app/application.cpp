#include"app/application.hpp"
#include "logger/logger.hpp"
#include<spdlog/cfg/argv.h>

namespace proxy::app{
  using namespace proxy::logger;

  void Application::Init_All(int argc, char **argv){

    Init_Logger();
    spdlog::cfg::load_argv_levels(argc, argv);

  }

  void Application::Run(int argc, char **argv){
    Init_All(argc,argv);
  }

}

