#include "../../inc/CommandHandler.hpp"
#include "../../inc/Server.hpp"
#include "../../inc/Channel.hpp"
#include "../../inc/Client.hpp"

// Utility functions for IRC command checks

bool checkChannelExists(Server& server, const std::string& channelName, int clientFd) {
    Channel* channel = server.getChannel(channelName);
    if (!channel) {
        std::string msg = "403 " + channelName + " :No such channel\r\n";
        send(clientFd, msg.c_str(), msg.length(), 0);
        return false;
    }
    return true;
}

bool checkClientOnChannel(Channel* channel, int clientFd, const std::string& channelName) {
    if (!channel->hasClient(clientFd)) {
        std::string msg = "442 " + channelName + " :You're not on that channel\r\n";
        send(clientFd, msg.c_str(), msg.length(), 0);
        return false;
    }
    return true;
}

bool checkIsOperator(Channel* channel, int clientFd, const std::string& channelName) {
    if (!channel->isOperator(clientFd)) {
        std::string msg = "482 " + channelName + " :You're not channel operator\r\n";
        send(clientFd, msg.c_str(), msg.length(), 0);
        return false;
    }
    return true;
}

bool checkTargetExists(Server& server, const std::string& targetNick, int clientFd) {
    Client* target = server.findClientByNickname(targetNick);
    if (!target) {
        std::string msg = "401 " + targetNick + " :No such nick/channel\r\n";
        send(clientFd, msg.c_str(), msg.length(), 0);
        return false;
    }
    return true;
}

void print_number_clients_registered(const Server& server)
{
    std::cout << "\n  -------------------         " << std::endl;
    std::cout << " # Clients Registered: " << server.countRegisteredClients() << RESET << std::endl;
    std::cout << "  -------------------         \n" << std::endl;
}
