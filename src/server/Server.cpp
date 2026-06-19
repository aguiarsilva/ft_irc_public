#include "../../inc/Server.hpp"

bool Server::shutdownRequested = false;

volatile sig_atomic_t Server::_stop = 0;

// === Canonical Form ===
// Default Constructor
Server::Server() : _port(0), _password(""), 
                    _serverSocketFd(-1) {}

// Parametric Constructor
Server::Server(int port, std::string password) : _port(port), _password(password)
{
    _setupSocket();
    return;
}

// Copy Constructor
Server::Server(Server const & src)
{
    *this = src;
}

// Copy Assignment Operator
Server& Server::operator=(const Server& src)
{
    if (this != &src)
    {
        _port = src._port;
        _password = src._password;
        _serverSocketFd = src._serverSocketFd;
    }
    return (*this);
}

// Destructor
Server::~Server()
{
    // Free all dynamically allocated channels
    for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it) {
        delete it->second;
    }
    _channels.clear();
    if (_serverSocketFd >= 0)
        close(_serverSocketFd);
    return;
}

// Getters
std::string Server::getServerPassword() const
{
    return (_password);
}

int Server::getServerPort() const
{
    return(_port);
}

std::map<std::string, Channel*>& Server::getChannels() 
{
    return _channels;
}

void Server::run()
{
    while (Server::shutdownRequested == false) // -> run the server until the signal is received
    {
        if ((poll(&_pollFds[0], _pollFds.size(), -1) == -1) && Server::shutdownRequested == false)
            throw(std::runtime_error("poll()failed"));
        for (size_t i = 0; i < _pollFds.size(); i++)
        {
            if (_pollFds[i].revents & POLLIN)
            {
                if (_pollFds[i].fd == _serverSocketFd)
                    this->_acceptClient();
                else
                    this->_handleClientMessage(_pollFds[i].fd);
            }
        }
    }
    closeFds();
}

void Server::handle_signal(int signum)
{
    (void)signum;
    std::cout << std::endl << "\nSignal Received!\n" << std::endl;
    Server::shutdownRequested = true;
    _stop = 1;
}
