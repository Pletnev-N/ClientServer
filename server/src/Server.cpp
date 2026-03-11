#include "Server.h"
#include "ClientSession.h"

#include <iostream>
#include <string>
#include <thread>
#include <memory>
#include <boost/asio.hpp>


Server::Server(unsigned short port)
    : acceptor(ioContext, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port))
{
}


void Server::Init()
{
}

void Server::Start()
{
    AcceptClient();

    std::vector<std::thread> threads;

    for (int i = 0; i < std::thread::hardware_concurrency(); i++)
    {
        threads.emplace_back([this]()
            {
                ioContext.run();
            });
    }

    for (auto& t : threads)
        t.join();
}

void Server::AcceptClient()
{
    acceptor.async_accept(
        [this](boost::system::error_code error, boost::asio::ip::tcp::socket socket)
        {
            AcceptClient();

            if (!error)
            {
                std::make_shared<ClientSession>(std::move(socket), storage)->Start();
            }
        });
}
