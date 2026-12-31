#include "session/tcp_session.hpp"
#include "logger/logger.hpp"
#include <exception>

namespace proxy::session {
using namespace proxy::logger;

asio::awaitable<void> Session::Run() {
  co_await Connect();
  co_await Relay();
}

void Session::Start() {
  asio::co_spawn(strand_, Run(),
                 [self = shared_from_this()](std::exception_ptr ep) {
                   if (!ep) {
                     return;
                   }

                   try {
                     std::rethrow_exception(ep);
                   } catch (std::exception &e) {
                     session_log->error("");
                   } catch (...) {
                     session_log->error("");
                   }
                 });
}

void Session::configure(tcp::socket &socket, std::string_view socket_name) {
  socket.set_option(tcp::no_delay(true));
  socket.set_option(asio::socket_base::keep_alive(true));
  session_log->debug("{} (fd={}) 配置完成", socket_name,
                     socket.native_handle());
}
} // namespace proxy::session
