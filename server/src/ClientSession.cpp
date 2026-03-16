#include "ClientSession.h"
#include "CommandProcessor.h"

#include <iostream>

std::atomic<int> ClientSession::nextId = 0;

ClientSession::ClientSession(boost::asio::ip::tcp::socket socket, Storage& storage)
    : socket(std::move(socket))
    , storage(storage)
    , id(++nextId)
{
    std::cout << "Client " << id << " connected." << std::endl;
}

void ClientSession::Start()
{
    Read();
}


void ClientSession::Read()
{
    auto self = shared_from_this();

    boost::asio::async_read_until(
        socket,
        buffer,
        '\n',
        [this, self](boost::system::error_code error, std::size_t length)
        {
            if (!error && length > 0)
            {
                /*std::cout << "Received from client " 
                    << id 
                    << ": "
                    << std::string(boost::asio::buffers_begin(buffer.data()), boost::asio::buffers_begin(buffer.data()) + length) 
                    << std::endl;*/
                std::istream stream(&buffer);
                std::string line;
                std::getline(stream, line);

                std::string response = HandleCommand(line);

                Write(response);
            }
        });
}

void ClientSession::Write(const std::string& response)
{
    auto self = shared_from_this();

    auto msg = std::make_shared<std::string>(response);

    boost::asio::async_write(
        socket,
        boost::asio::buffer(*msg),
        [this, self, msg](boost::system::error_code error, std::size_t)
        {
            if (!error)
                Read();
        });
}

std::string ClientSession::HandleCommand(std::string& cmd)
{
    //return "client " + std::to_string(id) + " " + cmd + "\n";

    if (cmd.back() == '\r')
    {
        cmd.pop_back();
    }

    if (cmd.rfind("get ", 0) == 0)
    {
        std::string key = cmd.substr(4);
        std::string val;
        if (!storage.Get(key, val))
            return "NOT_FOUND\n";

        return "client " + std::to_string(id) + " get response: " + val + "\n";
    }

    if (cmd.rfind("set ", 0) == 0)
    {
        std::string kv = cmd.substr(4);
        auto pos = kv.find('=');

        if (pos == std::string::npos)
            return "ERROR\n";

        std::string key = kv.substr(0, pos);
        std::string value = kv.substr(pos + 1);

        storage.Set(key, value);

        return "client " + std::to_string(id) + " set response: OK\n";
    }

    return "UNKNOWN_COMMAND\n";
}
