#include "inbound/tcp_listener.hpp"
#include "logger/logger.hpp"
#include <boost/asio/dispatch.hpp>

namespace proxy::inbound {
using namespace proxy::logger;

asio::awaitable<void> Listener::Accept_Loop() {
  listener_log->info("Listen Starting");
  co_return;
}

void Listener::Run() {
  asio::co_spawn(acceptor_.get_executor(), Accept_Loop(), asio::detached);
}

} // namespace proxy::inbound
