#pragma once
namespace proxy::app {

class Application {
private:
  void Init_All(int argc, char **argv);

public:
  void Run(int argc, char **argv);
};

} // namespace proxy::app
