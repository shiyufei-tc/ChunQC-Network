#include "app/application.hpp"

int main(int argc, char *argv[]) {

  proxy::app::Application application;
  application.Run(argc, argv);
  application.Close();
}
