#include "session/tcp_session.hpp"
#include "logger/logger.hpp"

namespace proxy::session {
using namespace proxy::logger;

void Session::Start() { Start(); }

void Session::configure() {
  client_socket_.set_option(tcp::no_delay(true));
  client_socket_.set_option(asio::socket_base::keep_alive(true));
  session_log->debug("socket 配置完成");
}
} // namespace proxy::session
