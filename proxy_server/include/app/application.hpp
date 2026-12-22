#pragma once
#include"server/server.hpp"
#include<optional>
namespace proxy::app {

  using namespace proxy::server;

class Application {
  private:
    std::optional<Server> server_;
private:
  void Init_All(int argc, char **argv);
  void Close_All();

public:
  void Run(int argc, char **argv);
  void Close();
};

} // namespace proxy::app
