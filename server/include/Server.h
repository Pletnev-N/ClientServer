#pragma once

#include "Storage.h"

#include <boost/asio.hpp>

class Server
{
public:
    Server(unsigned short port);
    bool Init();
    void Start();
    void AcceptClient();

private:
    boost::asio::io_context ioContext;
    boost::asio::ip::tcp::acceptor acceptor;
    Storage storage;
};