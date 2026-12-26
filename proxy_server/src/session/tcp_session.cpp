#include"session/tcp_session.hpp"
#include"logger/logger.hpp"

namespace proxy::session{
  using namespace proxy::logger;

  void Session::configure(){
    socket_.set_option(tcp::no_delay(true));
    socket_.set_option(asio::socket_base::keep_alive(true));
    session_log->debug("socket 配置完成");
  }
}
