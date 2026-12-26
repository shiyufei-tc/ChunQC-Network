#pragma once
#include <array>
#include <boost/asio.hpp>
#include <memory>

namespace proxy::session {

namespace asio = boost::asio;
namespace ip = boost::asio::ip;
using tcp = ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
private:
  tcp::socket client_socket_;
  std::array<char, 8192> client_buf_{};

private:
  asio::awaitable<void> Run();
  void configure();

public:
  Session(tcp::socket &&client_socket)
      : client_socket_(std::move(client_socket)) {
    configure();
  }
  void Start();
};

} // namespace proxy::session
