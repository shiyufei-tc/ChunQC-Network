#pragma once
#include <boost/asio.hpp>

namespace proxy::outbound {

namespace asio = boost::asio;
namespace ip = asio::ip;
using tcp = ip::tcp;

class Connector {
private:
  tcp::socket &server_socket_;

public:
  explicit Connector(tcp::socket &server_socket)
      : server_socket_(server_socket) {}

  asio::awaitable<void> Connect(tcp::endpoint endpoint);
};

} // namespace proxy::outbound
