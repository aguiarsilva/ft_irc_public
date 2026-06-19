#include "../../inc/CommandHandler.hpp"

void CommandHandler::handlePing(Server& server, Client& client, std::istringstream& iss)
{
    (void) server; // Maybe delete
    std::string token;
    iss >> token;
    if (token.empty())
    {
        token = ":";
    }
    std::string response = "PONG " + token + "\r\n";
    send(client.getSocketFd(), response.c_str(), response.length(), 0);

    std::cout << "PING received, sent " << response;
}