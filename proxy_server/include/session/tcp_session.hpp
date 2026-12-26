#pragma once
#include <boost/asio.hpp>
#include <memory>

namespace proxy::session {

namespace asio = boost::asio;
namespace ip = boost::asio::ip;
using tcp = ip::tcp;

class Session :public std::enable_shared_from_this<Session> {
private:
  tcp::socket socket_;

private:
  asio::awaitable<void> Run();
  void configure();

public:
  Session(tcp::socket &&socket) : socket_(std::move(socket)) {configure();}
  void Start();
};

} // namespace proxy::session
