#include "server/server.hpp"
#include "logger/logger.hpp"

namespace proxy::server {

using namespace proxy::logger;

void Server::Start() {
  server_log->info("Server Starting");

  /*
  for (int i = 0; i < 4; ++i) {
    threads_.emplace_back([this]() { io_ctx_.run(); });
  }
  */

  io_ctx_.run();

}

void Server::Run() {
  listener_.Run();
  Start();
}

void Server::Reset() {
  server_log->info("Server closing"); 
  guard_.reset();
  io_ctx_.stop();
  server_log->info("Server close Successfully");
}

} // namespace proxy::server
