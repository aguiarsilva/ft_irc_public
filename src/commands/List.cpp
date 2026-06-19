#include "../../inc/CommandHandler.hpp"
#include <sstream>

void CommandHandler::handleList(Server& server, Client& client, std::istringstream& iss)
{
    (void) iss; // Maybe delete
    std::string startMsg = ":server 321 " + client.getNickname() + " Channel :Users Name\r\n";
    send(client.getSocketFd(), startMsg.c_str(), startMsg.length(), 0);

    std::map<std::string, Channel*>& channels = server.getChannels();
    for (std::map<std::string, Channel*>::iterator it = channels.begin(); it != channels.end(); ++it)
    {
        Channel* channel = it->second;
        std::string channelName = channel->getName();
        int userCount = channel->getClients().size();
        std::string topic = channel->getTopic();
        std::ostringstream oss;
        oss << ":server 322 " << client.getNickname() << " " << channelName << " " << userCount << " :" << topic << "\r\n";
        std::string listMsg = oss.str();
        send(client.getSocketFd(), listMsg.c_str(), listMsg.length(), 0);
    }
    std::string endMsg = ":server 323 " + client.getNickname() + " :End of /LIST\r\n";
    send(client.getSocketFd(), endMsg.c_str(), endMsg.length(), 0);
}
