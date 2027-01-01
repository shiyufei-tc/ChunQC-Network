#include "inbound/tcp_listener.hpp"
#include "logger/logger.hpp"
#include "session/tcp_session.hpp"
#include <boost/asio/dispatch.hpp>
#include <exception>

namespace proxy::inbound {
using namespace proxy::logger;
using namespace proxy::session;

asio::awaitable<void> Listener::Accept_Loop() {
  listener_log->info("Listen Starting");

  while (!drain_.stop_requested()) {
    try {
      auto socket = co_await acceptor_.async_accept(asio::use_awaitable);
      listener_log->debug("接收了一个socket");

      if(drain_.stop_requested())
        co_return;

      auto session = std::make_shared<Session>(std::move(socket));
      session->Start(drain_.get_token());

    } catch (boost::system::system_error &e) {

      if (e.code() == asio::error::operation_aborted) {
        listener_log->error("Operation Aborted");
        co_return;
      }

      if (e.code() == asio::error::connection_aborted) {
        listener_log->error("Connection Aborted");
        continue;
      }

      throw;
    }
  }

  co_return;
}

void Listener::Run() {
  asio::co_spawn(acceptor_.get_executor(), Accept_Loop(),
                 [logger = listener_log](std::exception_ptr ep) {
                   Log_Exception(logger, ep);
                 });
}

void Listener::Stop() {

  if (drain_.stop_requested())
    return;

  boost::system::error_code ec;
  if (acceptor_.close(ec))
    listener_log->warn("Close listener failed {}",ec.message());

  drain_.request_stop();
}

} // namespace proxy::inbound
