#pragma once
namespace proxy::app {

class Application {
private:
  void Init_All(int argc, char **argv);
  void Close_All();

public:
  void Run(int argc, char **argv);
  void Close();
};

} // namespace proxy::app
