#include "../../inc/CommandHandler.hpp"

/*  
    Create the channel if it doesn't exist
    Add the client to it
    Send back message    
*/
void CommandHandler::handleJoin(Server& server, Client& client, std::istringstream& iss)
{
    std::string channelName;
    iss >> channelName;
    if (channelName.empty())
    {
        send(client.getSocketFd(), "461 JOIN :Not enough parameters\r\n", 35, 0);
        return;
    }
    if (channelName[0] != '#')
        channelName = "#" + channelName;
    Channel* channel = server.getChannel(channelName);
    bool isNew = false;
    if (!channel) 
    {
        channel = server.createChannel(channelName);
        isNew = true;
    }
    if (channel && channel->isInviteOnly() && !channel->isInvited(client.getSocketFd()))
    {
        std::string msg = ":server 473 " + client.getNickname() + " " + channelName + " :Cannot join channel (+i)\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    server.addClientToChannel(client.getSocketFd(), channelName);
    if (isNew) 
    {
        channel->addOperator(client.getSocketFd());
    }

    std::string joinMsg = ":" + client.getNickname() + " JOIN " + channelName + "\r\n";
    server.broadcastToChannel(channelName, joinMsg, -1);
    std::string names = server.getNamesListForChannel(channelName);
    std::string namesReply = ":server 353 " + client.getNickname() + " = " + channelName + " :" + names + "\r\n";
    std::string endReply = ":server 366 " + client.getNickname() + " " + channelName + " :End of /NAMES list.\r\n";
    send(client.getSocketFd(), namesReply.c_str(), namesReply.length(), 0);
    send(client.getSocketFd(), endReply.c_str(), endReply.length(), 0);
}
