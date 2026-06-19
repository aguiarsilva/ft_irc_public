#include "../../inc/CommandHandler.hpp"
#include <sstream>

void CommandHandler::handleNotice(Server& server, Client& client, std::istringstream& iss)
{
    std::string target, message;
    iss >> target;
    std::getline(iss, message);
    if (!message.empty() && message[0] == ' ')
        message = message.substr(1);
    if (target.empty() || message.empty())
        return; // No error reply for NOTICE

    if (target[0] == '#') {
        // Channel notice
        Channel* channel = server.getChannel(target);
        if (!channel)
            return;
        const std::map<int, Client*>& clients = channel->getClients();
        for (std::map<int, Client*>::const_iterator it = clients.begin(); it != clients.end(); ++it) {
            if (it->second->getSocketFd() != client.getSocketFd()) {
                std::string noticeMsg = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost NOTICE " + target + " :" + message + "\r\n";
                send(it->second->getSocketFd(), noticeMsg.c_str(), noticeMsg.length(), 0);
            }
        }
    } else {
        // User notice
        Client* targetClient = server.findClientByNickname(target);
        if (!targetClient || targetClient->getSocketFd() == client.getSocketFd())
            return;
        std::string noticeMsg = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost NOTICE " + target + " :" + message + "\r\n";
        send(targetClient->getSocketFd(), noticeMsg.c_str(), noticeMsg.length(), 0);
    }
}
