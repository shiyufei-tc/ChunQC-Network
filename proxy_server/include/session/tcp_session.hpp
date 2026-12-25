#pragma once
#include <boost/asio.hpp>
#include <memory>

namespace proxy::session {

namespace ip = boost::asio::ip;
using tcp = ip::tcp;

class Session : std::enable_shared_from_this<Session> {
private:
  tcp::socket socket_;

public:
  Session(tcp::socket &&socket) : socket_(std::move(socket)) {}
};

} // namespace proxy::session
