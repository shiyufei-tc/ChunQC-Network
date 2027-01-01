#include "session/tcp_session.hpp"
#include "logger/logger.hpp"
#include <exception>

namespace proxy::session {
using namespace proxy::logger;

asio::awaitable<void> Session::Run() {
  tcp::endpoint endpoint;
  co_await connector_.Connect(endpoint);
  co_await Relay();
  co_return;
}

void Session::Start(std::stop_token token) {
  asio::co_spawn(strand_, Run(),
                 [self = shared_from_this(),logger=session_log](std::exception_ptr ep) {
                   Log_Exception(logger,ep);
                 });
}

void Session::configure(tcp::socket &socket, std::string_view socket_name) {
  socket.set_option(tcp::no_delay(true));
  socket.set_option(asio::socket_base::keep_alive(true));
  session_log->debug("{} (fd={}) 配置完成", socket_name,
                     socket.native_handle());
}
} // namespace proxy::session
