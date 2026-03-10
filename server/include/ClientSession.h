#pragma once

#include "CommandProcessor.h"

#include <boost/asio.hpp>

class ClientSession : public std::enable_shared_from_this<ClientSession>
{
public:
    ClientSession(boost::asio::ip::tcp::socket socket);
    
    void Start();

private:

    void Read();
    void Write(const std::string& response);
    std::string HandleCommand(const std::string& cmd);

    boost::asio::ip::tcp::socket socket;
    boost::asio::streambuf buffer;
    CommandProcessor commandProcessor;
    
    static std::atomic<int> nextId;
    int id;
};