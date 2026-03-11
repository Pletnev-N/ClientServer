#pragma once

#include "CommandProcessor.h"
#include "Storage.h"

#include <boost/asio.hpp>

class ClientSession : public std::enable_shared_from_this<ClientSession>
{
public:
    ClientSession(boost::asio::ip::tcp::socket socket, Storage& storage);
    
    void Start();

private:

    void Read();
    void Write(const std::string& response);
    std::string HandleCommand(std::string& cmd);

    boost::asio::ip::tcp::socket socket;
    boost::asio::streambuf buffer;
    CommandProcessor commandProcessor;
    Storage& storage;
    
    static std::atomic<int> nextId;
    int id;
};