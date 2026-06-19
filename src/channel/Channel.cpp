#include "../../inc/Channel.hpp"

//Default constructor
Channel::Channel() : _name(""), _topic(""), _password(""),
                    _clients(), _operators(), _invitedClients(),
                    _inviteOnlyChannel(false), _channelUsrLimit(0),
                    _limitSet(false), _topicRestricted(false) {}

//Parametric Constructor
Channel::Channel(const std::string &name) : _name(name), _topic(""), _password(""),
                                            _clients(), _operators(), _invitedClients(),
                                            _inviteOnlyChannel(false), _channelUsrLimit(0),
                                            _limitSet(false),_topicRestricted(false) {}

//Copy Constructor
Channel::Channel(const Channel &obj)
{
    *this = obj;
}

//Copy assignement operator
Channel &Channel::operator=(const Channel &other)
{
    if (this != &other)
    {
        _name = other._name;
        _topic = other._topic;
        _password = other._password;
        _clients = other._clients;
        _operators = other._operators;
        _inviteOnlyChannel = other._inviteOnlyChannel;
        _channelUsrLimit = other._channelUsrLimit;
        _invitedClients = other._invitedClients;
    }
    return *this;
}

//Destructor
Channel::~Channel() {}

//getters
const std::string &Channel::getName() const
{
    return (_name);
}

const std::string &Channel::getTopic() const
{
    return (_topic);
}

std::map<int, Client*> &Channel::getClients()
{
    return _clients;
}

int Channel::getUsrLimit() const
{
    return _channelUsrLimit;
}

bool Channel::isInviteOnly() const
{
    return _inviteOnlyChannel;
}

bool Channel::hasPassword() const
{
    return !_password.empty();
}

bool Channel::isOperator(int clientSocket) const
{
    return std::find(_operators.begin(), _operators.end(), clientSocket) != _operators.end();
}

std::string Channel::getModeString() const
{
    std::string mode = "+";
    if (_inviteOnlyChannel)
        mode += "i";
    if (_topicRestricted)
        mode += "t";
    if (mode == "+")
        return ("");
    else
        return (mode);
}

//setters
void Channel::setTopic(const std::string &topic)
{
    _topic = topic;
}

void Channel::setPassword(const std::string &password)
{
    _password = password;
}

void Channel::setInviteOnly(bool inviteOnly)
{
    _inviteOnlyChannel = inviteOnly;
}

void Channel::setUsrLimit(int limit)
{
    _channelUsrLimit = limit;
}

void Channel::setTopicRestricted(bool restricted)
{
    this->_topicRestricted = restricted;
}

//extra functions
bool Channel::addClient(Client *client)
{
    int socket;

    if (!client)
        return false;

    socket = client->getSocketFd();
    if (_clients.find(socket) != _clients.end())
        return false;
    if (_channelUsrLimit > 0 && static_cast<int>(_clients.size()) >= _channelUsrLimit)
        return false;
    
    _clients[socket] = client;
    return true;
}

bool Channel::removeClient(int clientSocket)
{
    std::map<int, Client*>::iterator it = _clients.find(clientSocket);

    if (it == _clients.end())
        return false;
    _clients.erase(it);
    std::vector<int>::iterator opIt = std::find(_operators.begin(), _operators.end(), clientSocket);
    if (opIt != _operators.end())
        _operators.erase(opIt);
    return true;
}

void Channel::removePassword(void)
{
    _password.clear(); 
}

void Channel::removeUserLimit(void)
{
    _channelUsrLimit = 0;
    _limitSet = false;
}


bool Channel::hasClient(int clientSocket) const
{
    return _clients.find(clientSocket) != _clients.end();
}

bool Channel::checkPassword(const std::string &password) const
{
    if (_password.empty())
        return true;
    return _password == password;
}

void Channel::addOperator(int clientSocket)
{
    if (!hasClient(clientSocket))
        return;
    if (!isOperator(clientSocket))
        _operators.push_back(clientSocket);
}

void Channel::removeOperator(int clientSocket)
{
    std::vector<int>::iterator it = std::find(_operators.begin(), _operators.end(), clientSocket);
    if (it != _operators.end())
        _operators.erase(it);
}

void Channel::broadcastMessage(const std::string &message, int exceptSocket)
{
    for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        if (it->first == exceptSocket)
            continue;
        Client* client = it->second;
        if (client->getState() == Client::STOPPED)
            client->bufferMessage(message);
        else
            send(it->first, message.c_str(), message.length(), 0);
    }
}

void Channel::sendMessage(const std::string &message, int socket)
{
    send(socket, message.c_str(), message.length(), 0);
}

std::string Channel::getMembersList() const
{
    std::string members;
    for (std::map<int, Client*>::const_iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        if (isOperator(it->first))
            members += "@";
        members += it->second->getNickname() + " ";
    }
    return members;
}

bool Channel::isEmpty() const
{
    return _clients.empty();
}

void Channel::inviteClient(int clientFd) 
{
    _invitedClients.insert(clientFd);
}

bool Channel::isInvited(int clientFd) const 
{
    return _invitedClients.find(clientFd) != _invitedClients.end();
}
