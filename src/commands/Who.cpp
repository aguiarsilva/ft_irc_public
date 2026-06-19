#include "../../inc/CommandHandler.hpp"
#include <sstream>

void CommandHandler::handleWho(Server& server, Client& client, std::istringstream& iss)
{
    std::string param;
    iss >> param;
    if (param.empty()) {
        // WHO with no parameters: list all visible users
        std::map<int, Client>& clients = server.getAllClients();
        for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); ++it) {
            Client& other = it->second;
            if (!other.isAuthenticated() || other.getNickname().empty())
                continue;
            // If you have invisible mode, check here. Otherwise, skip.
            std::string msg = ":server 352 ";
            msg += client.getNickname();
            msg += " * "; // channel is * for WHO with no param
            msg += other.getUsername();
            msg += " ";
            msg += other.getIP(); // Use IP as hostname fallback
            msg += " server ";
            msg += other.getNickname();
            msg += " H :0 ";
            msg += other.getUsername(); // Use username as realname fallback
            msg += "\r\n";
            send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        }
        std::string endMsg = ":server 315 ";
        endMsg += client.getNickname();
        endMsg += " * :End of WHO list\r\n";
        send(client.getSocketFd(), endMsg.c_str(), endMsg.length(), 0);
        return;
    }
    std::string channelName = param;
    Channel* channel = server.getChannel(channelName);
    if (!channel) {
        std::string msg = ":server 403 " + channelName + " :No such channel\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    std::map<int, Client*>& clients = channel->getClients();
    for (std::map<int, Client*>::iterator it = clients.begin(); it != clients.end(); ++it) {
        Client* c = it->second;
        std::string msg = ":server 352 " + client.getNickname() + " " + channelName + " ~" + c->getUsername() + " localhost server " + c->getNickname();
        if (channel->isOperator(c->getSocketFd()))
            msg += " @";
        msg += " :0 " + c->getUsername() + "\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
    }
    std::string endMsg = ":server 315 " + client.getNickname() + " " + channelName + " :End of /WHO list\r\n";
    send(client.getSocketFd(), endMsg.c_str(), endMsg.length(), 0);
}
