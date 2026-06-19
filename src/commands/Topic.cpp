#include "../../inc/CommandHandler.hpp"

void CommandHandler::handleTopic(Server& server, Client& client, std::istringstream& iss)
{
    std::string channelName;
    iss >> channelName;
    std::string topic;
    std::getline(iss, topic);
    // Remove leading space or ':' from topic if present
    if (!topic.empty() && topic[0] == ' ')
        topic = topic.substr(1);
    if (!topic.empty() && topic[0] == ':')
        topic = topic.substr(1);

    if (channelName.empty()) {
        std::string msg = "461 TOPIC :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }
    if (!checkChannelExists(server, channelName, client.getSocketFd()))
        return;
    Channel* channel = server.getChannel(channelName);
    if (!checkClientOnChannel(channel, client.getSocketFd(), channelName))
        return;

    // If the user provided a topic parameter (even if empty), erase the topic
    if (!topic.empty() || (iss && topic.empty())) {
        // Setting or erasing topic: must be operator
        if (!checkIsOperator(channel, client.getSocketFd(), channelName))
            return;
        channel->setTopic(topic);
        std::string topicMsg = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost TOPIC " + channelName + " :" + topic + "\r\n";
        server.broadcastToChannel(channelName, topicMsg, -1);
        return;
    }
    // If no topic is provided, just return the current topic
    if (channel->getTopic().empty()) {
        std::string msg = ":server 331 " + client.getNickname() + " " + channelName + " :No topic is set\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
    } else {
        std::string msg = ":server 332 " + client.getNickname() + " " + channelName + " :" + channel->getTopic() + "\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
    }
    return;
}
