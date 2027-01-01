#pragma once
#include <array>
#include <boost/asio.hpp>

namespace proxy::relay {

namespace asio = boost::asio;
namespace ip = asio::ip;
using tcp = ip::tcp;

class Relay {
private:
  tcp::socket &client_socket_;
  tcp::socket &server_socket_;

private:
  asio::awaitable<std::size_t> Read_From(tcp::socket &socket,
                                         std::array<char, 8192> &buf);
  asio::awaitable<void> Write_To(tcp::socket &socket,
                                 std::array<char, 8192> &buf,
                                 std::size_t length);
  asio::awaitable<void> Client_To_Server();
  asio::awaitable<void> Server_To_Client();

public:
  Relay(tcp::socket &client_socket, tcp::socket &server_socket)
      : client_socket_(client_socket), server_socket_(server_socket) {}
  asio::awaitable<void> Run();
};

} // namespace proxy::relay
