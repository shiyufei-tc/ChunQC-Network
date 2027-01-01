#pragma once

#include "outbound/tcp_connector.hpp"

#include <boost/asio.hpp>
#include <memory>
#include <string_view>
#include<stop_token>

namespace proxy::session {

using namespace proxy::outbound;

namespace asio = boost::asio;
namespace ip = boost::asio::ip;
using tcp = ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
private:
  tcp::socket client_socket_;
  tcp::socket server_socket_;

  asio::strand<asio::any_io_executor> strand_;

  Connector connector_;

private:
  asio::awaitable<void> Connect();
  asio::awaitable<void> Relay();
  asio::awaitable<void> Run();
  void configure(tcp::socket &socket, std::string_view socket_name);

public:
  explicit Session(tcp::socket &&client_socket)
      : client_socket_(std::move(client_socket)),
        server_socket_(client_socket_.get_executor()),
        strand_(asio::make_strand(client_socket_.get_executor())),
        connector_(server_socket_) {
    configure(client_socket_, "client_socket_");
  }
  void Start(std::stop_token token);
};

} // namespace proxy::session
