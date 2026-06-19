
#include "../../inc/CommandHandler.hpp"

void CommandHandler::handleKick(Server& server, Client& client, std::istringstream& iss)
{
    std::string channelName, targetNick, comment;
    iss >> channelName >> targetNick;
    std::getline(iss, comment);
    if (!comment.empty() && comment[0] == ' ')
        comment = comment.substr(1);
    if (channelName.empty() || targetNick.empty()) {
        std::string msg = "461 KICK :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    if (channelName[0] != '#')
        channelName = "#" + channelName;
    if (!checkChannelExists(server, channelName, client.getSocketFd()))
        return;
    Channel* channel = server.getChannel(channelName);
    if (!checkIsOperator(channel, client.getSocketFd(), channelName))
        return;
    if (!checkTargetExists(server, targetNick, client.getSocketFd()))
        return;
    Client* target = server.findClientByNickname(targetNick);
    if (!checkClientOnChannel(channel, target->getSocketFd(), channelName)) {
        std::string msg = "441 " + targetNick + " " + channelName + " :They aren't on that channel\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    // Remove target from channel
    channel->removeClient(target->getSocketFd());
    std::string kickMsg = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost KICK " + channelName + " " + targetNick + " :" + (comment.empty() ? targetNick : comment) + "\r\n";
    server.broadcastToChannel(channelName, kickMsg, -1);
    send(target->getSocketFd(), kickMsg.c_str(), kickMsg.length(), 0);
}
