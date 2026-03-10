#pragma once

#include <boost/asio.hpp>

class Server
{
public:
    Server(unsigned short port);
    void Init();
    void Start();
    void AcceptClient();

private:
    boost::asio::io_context ioContext;
    boost::asio::ip::tcp::acceptor acceptor;
};