#include "../../inc/CommandHandler.hpp"

void CommandHandler::handlePass(Server& server, Client& client, std::istringstream& iss)
{   
    if (client.isAuthenticated())
    {
        std::string msg = "462 :You may not reregister\r\n";
        std::cout << msg << std::endl;
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    std::string password;
    iss >> password;

    if (password.empty())
    {
        std::string msg = "461 PASS :Not enough parameters\r\n";
        std::cout << msg << std::endl;
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    if (password != server.getServerPassword())
    {
        std::string msg = "464 :Password incorrect\r\n";
        std::cout << RED << msg << RESET << std::endl;
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        // close(client.getSocketFd());
        return;
    }
    client.setAuthenticate();
    client.incStage();
    std::cout << GREEN << "Client " << client.getSocketFd() - 3 << ": " << "Password correct! " << "(" << client.getStage() << "/3)\r\n" << RESET << std::endl;
}
