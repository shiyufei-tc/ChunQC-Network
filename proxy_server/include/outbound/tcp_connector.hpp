#pragma once
#include <boost/asio.hpp>

namespace proxy::outbound {

namespace asio = boost::asio;
namespace ip = asio::ip;
using tcp = ip::tcp;

class Connecter {
private:
  tcp::socket &server_socket_;

private:
public:
  explicit Connecter(tcp::socket &server_socket)
      : server_socket_(server_socket) {}
};

} // namespace proxy::outbound
