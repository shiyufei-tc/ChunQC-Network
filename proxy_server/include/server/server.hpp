#pragma once
#include "inbound/tcp_listener.hpp"
#include <boost/asio.hpp>
#include <cstdint>

namespace proxy::server {

using namespace proxy::inbound;
namespace asio = boost::asio;

class Server {
private:
  asio::io_context io_ctx_;
  Listener listener_;

private:
  void Start();

public:
  explicit Server(uint16_t port) : listener_(io_ctx_, port) {}
  void Run();
  void Reset();
};

} // namespace proxy::server
