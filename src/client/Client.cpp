#include "../../inc/Client.hpp"

// === Canonical Form ===

// Default Constructor
Client::Client() :
    fd(-1),
    _socket_fd(-1),
    _ip(""),
    _nickname(""),
    _username(""),
    _realname(""),
    _authenticated(false),
    _messageBuffer(""),
    _hasNick(false),
    _hasUser(false),
    _registered(false),
    _stage(0),
    _state(ACTIVE)
{
    return;
}

// Parametric Constructor
Client::Client(int socket_fd) :
    fd(-1),
    _socket_fd(socket_fd),
    _ip(""),
    _nickname(""),
    _username(""),
    _realname(""),
    _authenticated(false),
    _messageBuffer(""),
    _hasNick(false),
    _hasUser(false),
    _registered(false),
    _stage(0),
    _state(ACTIVE)
{
    return;
}


// Copy Constructor
Client::Client(const Client& src)
    : fd(src.fd),
      _socket_fd(src._socket_fd),
      _ip(src._ip),
      _nickname(src._nickname),
      _username(src._username),
      _realname(src._realname),
      _authenticated(src._authenticated),
      _messageBuffer(src._messageBuffer),
      _hasNick(src._hasNick),
      _hasUser(src._hasUser),
      _registered(src._registered),
      _stage(src._stage),
      _state(src._state),
      _msgQueue(src._msgQueue)
{
    return;
}

// Copy Assignment Operator
Client& Client::operator=(const Client& src)
{
    if (this != &src)
    {
        fd = src.fd;
        _socket_fd = src._socket_fd;
        _ip = src._ip;
        _nickname = src._nickname;
        _username = src._username;
        _realname = src._realname;
        _authenticated = src._authenticated;
        _messageBuffer = src._messageBuffer;
        _hasNick = src._hasNick;
        _hasUser = src._hasUser;
        _registered = src._registered;
        _stage = src._stage;
        _state = src._state;
        _msgQueue = src._msgQueue;
    }
    return (*this);
}

// Destructor
Client::~Client()
{
    return;
}

// === Getters ===
int Client::getSocketFd() const
{
    return (_socket_fd);
}

std::string Client::getIP() const
{
    return (_ip);
}

std::string Client::getNickname() const
{
    return (_nickname);
}

std::string Client::getUsername() const
{
    return (_username);
}

// === Setters ===
void Client::setNickname(const std::string &nickname)
{
    _nickname = nickname;
    _hasNick = true;
}

void Client::setUsername(const std::string &username)
{
    _username = username;
    _hasUser = true;
}

void Client::setAuthenticate()
{
    _authenticated = true;
}

// === Checks ===
bool Client::isAuthenticated() const
{
    return (_authenticated);
}

bool Client::hasNickname() const
{
    return _hasNick;
}

bool Client::hasUsername() const
{
    return _hasUser;
}

bool Client::hasCompletedRegistration() const
{
    return (_hasNick && _hasUser);
}

bool Client::isRegistered() const
{
    return (_registered);
}

// === Messages Handling ===
void Client::appendToBuffer(const std::string &data)
{
    _messageBuffer += data;
}

std::vector<std::string> Client::getCompleteMessages()
{
    std::vector<std::string> messages;

    size_t pos;
    while ((pos = _messageBuffer.find('\n')) != std::string::npos)
    {
        std::string line = _messageBuffer.substr(0, pos);
        _messageBuffer.erase(0, pos + 1);
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);
        messages.push_back(line);
    }
    return messages;
}

int Client::getFd() const
{
    return (fd);
}

// void Client::setFd(int fd)
// {
//     fd = fd;
// }

// void Client::setIpAddr(std::string IPaddr)
// {
//     IPaddr = IPaddr;
// }


void Client::incStage()
{
    this->_stage++;
}

int Client::getStage() const
{
    return(_stage);
}

void Client::setRegistered()
{
    this->_registered = true;
}

Client::State Client::getState() const {
    return _state;
}

void Client::flushBuffer() {
    while (!_msgQueue.empty()) {
        send(getSocketFd(), _msgQueue.front().c_str(), _msgQueue.front().length(), 0);
        _msgQueue.pop();
    }
}