#include"server/server.hpp"
#include"logger/logger.hpp"
#include<vector>
#include<thread>

namespace proxy::server{

  using namespace proxy::logger;

  void Server::Start(){
    server_log->info("Server Starting");
    auto guard=asio::make_work_guard(io_ctx_);

    std::vector<std::thread> threads;

    for(int i=0;i<4;++i)
    {
      threads.emplace_back([this](){
        io_ctx_.run();
      });
    }

    for(auto &thread:threads){
      thread.join();
    }
  }

  void Server::Run(){
    listener_.Run();
    Start();
  }

  void Server::Reset(){
    server_log->info("Server closing");
  }

}
