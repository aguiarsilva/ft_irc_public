#include "../../inc/CommandHandler.hpp"

void CommandHandler::handleInvite(Server& server, Client& client, std::istringstream& iss)
{
    std::string targetNick, channelName;
    iss >> targetNick >> channelName;

    if (targetNick.empty() || channelName.empty()) {
        std::string msg = "461 INVITE :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    if (channelName[0] != '#')
        channelName = "#" + channelName;
    if (!checkChannelExists(server, channelName, client.getSocketFd()))
        return;
    Channel* channel = server.getChannel(channelName);
    if (!checkClientOnChannel(channel, client.getSocketFd(), channelName))
        return;
    if (!checkIsOperator(channel, client.getSocketFd(), channelName))
        return;
    if (!checkTargetExists(server, targetNick, client.getSocketFd()))
        return;
    Client* target = server.findClientByNickname(targetNick);
    // TODO: Add target to channel's invite list (implement in Channel if needed)
    channel->inviteClient(target->getSocketFd());
    // Send RPL_INVITING (341) to inviter
    std::string inviteMsg = ":server 341 " + client.getNickname() + " " + targetNick + " " + channelName + "\r\n";
    send(client.getSocketFd(), inviteMsg.c_str(), inviteMsg.length(), 0);
    // Notify the invitee
    std::string noticeMsg = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost INVITE " + targetNick + " " + channelName + "\r\n";
    send(target->getSocketFd(), noticeMsg.c_str(), noticeMsg.length(), 0);
}
