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

  while (true) {
    try {
      auto socket = co_await acceptor_.async_accept(asio::use_awaitable);
      listener_log->debug("接收了一个socket");

      std::make_shared<Session>(std::move(socket))->Start();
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
}

void Listener::Run() {
  asio::co_spawn(acceptor_.get_executor(), Accept_Loop(),
                 [](std::exception_ptr ep) {

                   if (!ep)
                     return;

                   try {
                     std::rethrow_exception(ep);
                   } catch (std::exception &e) {
                     listener_log->error("Accept Error:{}", e.what());
                   } catch (...) {
                     listener_log->error("Accept Unknow Error");
                   }
                 });
}

} // namespace proxy::inbound
