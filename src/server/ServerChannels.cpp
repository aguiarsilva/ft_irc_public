#include "../../inc/Server.hpp"

bool Server::addClientToChannel(int clientSocket, const std::string &channelName) 
{
    Channel* channel = createChannel(channelName);
    std::map<int, Client>::iterator it = _clients.find(clientSocket);
    if (channel && it != _clients.end())
    return channel->addClient(&(it->second));
    return false;
}

void Server::broadcastToChannel(const std::string &channelName, const std::string &message, int exceptSocket) 
{
    Channel* channel = findChannel(channelName);
    if (channel)
        channel->broadcastMessage(message, exceptSocket);
}

Channel* Server::createChannel(const std::string &name) 
{
    std::string norm = normalizeChannelName(name);
    if (_channels.find(norm) == _channels.end())
    _channels[norm] = new Channel(norm);
    return _channels[norm];
}

std::string Server::getNamesListForChannel(const std::string &channelName) 
{
    Channel* channel = findChannel(channelName);
    if (channel)
    {
        return channel->getMembersList();
    }
    return "";
}

Channel* Server::getChannel(const std::string &name) 
{
    return findChannel(name);
}

// Returns a vector of channel names the client is in
std::vector<std::string> Server::getChannelsOfClient(int fd) 
{
    std::vector<std::string> result;
    for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it) {
        if (it->second->hasClient(fd))
        result.push_back(it->first);
    }
    return result;
}

Channel* Server::findChannel(const std::string &name) 
{
    std::string norm = normalizeChannelName(name);
    std::map<std::string, Channel*>::iterator it = _channels.find(norm);
    if (it != _channels.end())
        return it->second;
    return NULL;
}

bool Server::removeChannel(const std::string &name) 
{
    std::string norm = normalizeChannelName(name);
    std::map<std::string, Channel*>::iterator it = _channels.find(norm);
    if (it != _channels.end()) {
        delete it->second;
        _channels.erase(it);
        return true;
    }
    return false;
}

// Removes a client from a channel and deletes the channel if empty
void Server::removeClientFromChannel(int fd, const std::string& channelName)
{
    Channel* channel = findChannel(channelName);
    if (!channel)
        return;
    channel->removeClient(fd);
    if (channel->isEmpty()) {
        removeChannel(channelName);
    } else {
        channel->autoAssignOperator();
    }
}
