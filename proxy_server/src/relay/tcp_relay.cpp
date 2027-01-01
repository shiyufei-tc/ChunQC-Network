#include "relay/tcp_relay.hpp"
#include "logger/logger.hpp"
#include <boost/asio/experimental/awaitable_operators.hpp>

namespace proxy::relay {

using namespace proxy::logger;
using namespace asio::experimental::awaitable_operators;

asio::awaitable<std::size_t> Relay::Read_From(tcp::socket &socket,
                                              std::array<char, 8192> &buf) {
  relay_log->info("Read Starting");
  std::size_t length =
      co_await socket.async_read_some(asio::buffer(buf), asio::use_awaitable);
  relay_log->info("Read Successfully");

  co_return length;
}

asio::awaitable<void> Relay::Write_To(tcp::socket &socket,
                                      std::array<char, 8192> &buf,
                                      std::size_t length) {
  relay_log->info("Write Starting");
  co_await asio::async_write(socket, asio::buffer(buf, length),
                             asio::use_awaitable);
  relay_log->info("Write Successfully");

  co_return;
}

asio::awaitable<void> Relay::Client_To_Server() {
  std::array<char, 8192> buf{};
  auto length = co_await Read_From(client_socket_, buf);
  co_await Write_To(server_socket_, buf, length);

  co_return;
}

asio::awaitable<void> Relay::Server_To_Client() {
  std::array<char, 8192> buf{};
  auto length = co_await Read_From(server_socket_, buf);
  co_await Write_To(client_socket_, buf, length);

  co_return;
}

asio::awaitable<void> Relay::Run() {

  co_await (Client_To_Server() && Server_To_Client());
  co_return;
}
} // namespace proxy::relay
