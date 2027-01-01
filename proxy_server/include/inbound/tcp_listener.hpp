#pragma once
#include <boost/asio.hpp>
#include <cstdint>
#include <stop_token>

namespace proxy::inbound {

namespace asio = boost::asio;
namespace ip = boost::asio::ip;
using tcp = ip::tcp;

class Listener {
private:
  tcp::endpoint endpoint_;
  tcp::acceptor acceptor_;
  std::stop_source drain_;

private:
  asio::awaitable<void> Accept_Loop();

public:
  explicit Listener(asio::io_context &io_ctx, uint16_t port)
      : endpoint_(tcp::v4(), port), acceptor_(io_ctx, endpoint_) {}
  void Run();
  void Stop();
};

} // namespace proxy::inbound
