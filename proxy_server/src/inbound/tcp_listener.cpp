#include "inbound/tcp_listener.hpp"
#include "logger/logger.hpp"
#include "session/tcp_session.hpp"
#include <boost/asio/dispatch.hpp>

namespace proxy::inbound {
using namespace proxy::logger;
using namespace proxy::session;

asio::awaitable<void> Listener::Accept_Loop() {
  listener_log->info("Listen Starting");

  while (true) {
    auto socket=co_await acceptor_.async_accept(asio::use_awaitable);
    listener_log->debug("接收了一个socket");
    std::make_shared<Session>(std::move(socket))->Start();
  }
}

void Listener::Run() {
  asio::co_spawn(acceptor_.get_executor(), Accept_Loop(), asio::detached);
}

} // namespace proxy::inbound
