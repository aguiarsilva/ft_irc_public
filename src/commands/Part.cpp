#include "../../inc/CommandHandler.hpp"
#include <sstream>
#include <algorithm>

void CommandHandler::handlePart(Server& server, Client& client, std::istringstream& iss)
{
    std::string channelName;
    iss >> channelName;
    if (channelName.empty()) {
        std::string msg = ":server 461 PART :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    if (channelName[0] != '#')
        channelName = "#" + channelName;
    Channel* channel = server.getChannel(channelName);
    if (!channel || !channel->hasClient(client.getSocketFd())) {
        std::string msg = ":server 442 " + channelName + " :You're not on that channel\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    // Broadcast PART message to channel
    std::string partMsg = ":" + client.getNickname() + " is leaving the channel " + channelName + "\r\n";
    channel->broadcastMessage(partMsg, -1);
    // Remove client from channel
    server.removeClientFromChannel(client.getSocketFd(), channelName);
}
