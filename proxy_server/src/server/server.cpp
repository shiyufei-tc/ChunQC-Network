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
  signals_.async_wait([this](boost::system::error_code ec,int sig){
    if(ec)
      return;

    server_log->info("receive closing signal {}",sig);
    listener_.Stop();
    guard_.reset();

  });

  listener_.Run();
  Start();

  server_log->info("server closed");
}

void Server::Reset() {
  server_log->info("Server closing"); 
  io_ctx_.stop();
  server_log->info("Server close Successfully");
}

} // namespace proxy::server
