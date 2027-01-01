#pragma once
#include "inbound/tcp_listener.hpp"
#include <boost/asio.hpp>
#include <cstdint>
#include <thread>
#include <vector>
#include<csignal>

namespace proxy::server {

using namespace proxy::inbound;
namespace asio = boost::asio;

class Server {
private:
  asio::io_context io_ctx_;
  Listener listener_;
  std::vector<std::jthread> threads_;
  asio::executor_work_guard<asio::io_context::executor_type> guard_;
  asio::signal_set signals_;

private:
  void Start();

public:
  explicit Server(uint16_t port) : listener_(io_ctx_, port),guard_(asio::make_work_guard(io_ctx_)) ,signals_(io_ctx_,SIGINT,SIGTERM){}
  void Run();
  void Reset();
};

} // namespace proxy::server
