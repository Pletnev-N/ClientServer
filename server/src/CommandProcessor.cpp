#include "CommandProcessor.h"

#include <iostream>
#include <boost/asio.hpp>

void CommandProcessor::Process(std::string& command)
{
    std::cout << "Received command: " << command << std::endl;

    // Remove carriage return \r if client is Windows/Telnet
    if (!command.empty() && command.back() == '\r') command.pop_back();

    if (command.rfind("$get ", 0) == 0)
    {
        std::string key = command.substr(5);
        std::cout << "Action: GET, Key: " << key << std::endl;

        std::string response = "Value for " + key + " is [dummy]\n";
    }
    else if (command.rfind("$set ", 0) == 0)
    {
        std::string kv = command.substr(5);
        size_t pos = kv.find('=');
        if (pos != std::string::npos)
        {
            std::string key = kv.substr(0, pos);
            std::string value = kv.substr(pos + 1);
            std::cout << "Action: SET, Key: " << key << ", Value: " << value << std::endl;
        }
    }
    else
    {
        //boost::asio::write(socket, boost::asio::buffer("ERROR: Unknown Command\n"), error);
    }
}