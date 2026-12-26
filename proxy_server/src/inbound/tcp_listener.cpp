#include "inbound/tcp_listener.hpp"
#include "logger/logger.hpp"

namespace proxy::inbound {
using namespace proxy::logger;

asio::awaitable<void> Listener::Accept_Loop() {}

void Listener::Run() {}

} // namespace proxy::inbound
