
#include "../../inc/CommandHandler.hpp"

void CommandHandler::handlePrivmsg(Server& server, Client& client, std::istringstream& iss)
{
    std::string target, message;

    iss >> target;
    std::getline(iss, message);
    if (!message.empty() && message[0] == ' ')
        message = message.substr(1);
    if (target.empty() || message.empty()) 
    {
        std::string msg = "461 PRIVMSG :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    
    // Message to Channel
    if (target[0] == '#') 
    {
        Channel* channel = server.findChannel(target);
        if (!channel) 
        {
            std::string msg = "403 " + target + " :No such channel\r\n";
            send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
            return;
        }
        if (!channel->hasClient(client.getSocketFd())) 
        {
            std::string msg = "442 " + target + " :You're not on that channel\r\n";
            send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
            return;
        }
        std::string privmsg = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost PRIVMSG " + target + " :" + message + "\r\n";
        server.broadcastToChannel(target, privmsg, client.getSocketFd());
    }
    // Message to User
    else 
    {
        Client* targetClient = server.findClientByNickname(target);
        if (!targetClient || !targetClient->isRegistered())
        {
            std::string msg = "401 " + target + " :No such nick/channel\r\n";
            send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
            return;
        }
        std::string prefix = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost";
        std::string msgLine = prefix + " PRIVMSG " + target + " :" + message + "\r\n";

        send(targetClient->getSocketFd(), msgLine.c_str(), msgLine.length(), 0);

    }
}
