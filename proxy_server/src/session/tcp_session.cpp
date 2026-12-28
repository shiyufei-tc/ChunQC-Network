#include "session/tcp_session.hpp"
#include "logger/logger.hpp"

namespace proxy::session {
using namespace proxy::logger;

void Session::Start() {}

void Session::configure(tcp::socket &socket, std::string_view socket_name) {
  socket.set_option(tcp::no_delay(true));
  socket.set_option(asio::socket_base::keep_alive(true));
  session_log->debug("{} (fd={}) 配置完成", socket_name,
                     socket.native_handle());
}
} // namespace proxy::session
