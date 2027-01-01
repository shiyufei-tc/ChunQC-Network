#include"outbound/tcp_connector.hpp"
#include"logger/logger.hpp"

namespace proxy::outbound{

  using namespace proxy::logger;

  asio::awaitable<void> Connector::Connect(tcp::endpoint endpoint){

    connector_log->info("Connecting To Target Server");

    co_await server_socket_.async_connect(endpoint,asio::use_awaitable);

    connector_log->info("Connect To Target Server successfully");
    co_return;
  }
}
