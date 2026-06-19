#include "../../inc/Server.hpp"

int Server::_acceptClient()
{
    struct sockaddr_in clientAddr;
    socklen_t clientLen = sizeof(clientAddr);
    
    int clientSocket = accept(_serverSocketFd, (sockaddr *)&(clientAddr), &clientLen);
    if (clientSocket < 0)
    {
        std::cerr << "Error: Failed to accept client.\n";
        if (errno != EAGAIN && errno != EWOULDBLOCK)
            std::cerr << "Error: accept() failed with errno " << errno << std::endl;
        return (-1);
    }
    int flags = fcntl(clientSocket, F_SETFL, O_NONBLOCK);
    if (flags < 0)
    {
        std::cerr << "Error: Failed to get socket flags." << std::endl;
        close(clientSocket);
        return (-1);
    }
    if (fcntl(clientSocket, F_SETFL, flags | O_NONBLOCK) < 0)
    {
        std::cerr << "Error: Failed to set non-blocking mode." << std::endl;
        close(clientSocket);
        return (-1);
    }
    
    struct pollfd pfd;
    pfd.fd = clientSocket;
    pfd.events = POLLIN;
    pfd.revents = 0;
    
    // Add client to internal structures
    Client client(clientSocket);

    // std::cout << "The client socket is: " << client.getSocketFd() << std::endl;
    // client.SetFd(clientSocket);

    client.setIpAdd(inet_ntoa((clientAddr.sin_addr)));
    // _clients.push_back(client);
    _clients[clientSocket] = client;
    _pollFds.push_back(pfd);
    
    int clientNumber = clientSocket - 3;
    std::cout << BLUE << "\nClient <"  << clientNumber << "> Connected" << WHITE << std::endl;
    print_number_clients_connected(*this);
    return (clientSocket);
}

void Server::_disconnectClient(int fd)
{
    // Remove client from all channels first
    for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it) {
        it->second->removeClient(fd);
    }

    close(fd);
    _clients.erase(fd);
    for (size_t i = 0; i < _pollFds.size(); ++i)
    {
        if (_pollFds[i].fd == fd)
        {
            _pollFds.erase(_pollFds.begin() + i);
            break;
        }
    }
}

size_t Server::getClientCount() const
{
    return(_clients.size());
}

void Server::_handleClientMessage(int clientSocket)
{
    // Validate client
    std::map<int, Client>::iterator it = _clients.find(clientSocket);
    if (it == _clients.end())
    {
        std::cerr << "Error: Attempt to read from unkown client" << clientSocket << std::endl;
        return;
    }

    // char buffer[1024];
    char buffer[512]; // 512 bytes limit including \r\n
    std::fill(buffer, buffer + sizeof(buffer), 0);

    ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesRead < 0)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
        {
            // Client temporarily unavailable (could be stopped with Ctrl-Z)
            it->second.setState(Client::STOPPED);
            return;
        }
        std::cerr << RED << "Error: recv() failed for client " << clientSocket - 2 << " with errno: " << errno << RESET << std::endl;
        return;
    }
    if (bytesRead == 0)
    {
        int clientSocketNumber = clientSocket - 3;
        std::cout << RED << "Client <" << clientSocketNumber << "> Disconnected" << RESET << std::endl;
        _disconnectClient(clientSocket);
        close(clientSocket);
        print_number_clients_connected(*this);
        return;
    }

    if (bytesRead > 510)
    {
        std::string errorMsg = "417 " + it->second.getNickname() + " :Input line too long (max 512 bytes including CRLF)\r\n";
        send(clientSocket, errorMsg.c_str(), errorMsg.length(), 0);
        std::cout << RED << errorMsg << std::endl;
        return;
    }

    // If client was STOPPED and now sent data, mark as ACTIVE and flush buffer
    if (it->second.getState() == Client::STOPPED)
    {
        it->second.setState(Client::ACTIVE);
        it->second.flushBuffer();
    }

    buffer[bytesRead] = '\0';
    std::string message(buffer);

    Client& client = it->second;
    client.appendToBuffer(message);
    std::vector<std::string> commands = client.getCompleteMessages();
    for (size_t i = 0; i < commands.size(); ++i)
    {
        CommandHandler::processCommand(*this, client, commands[i]);
    }
}

int Server::countRegisteredClients() const
{
    int count = 0;
    for (std::map<int, Client>::const_iterator it = _clients.begin(); it != _clients.end(); ++it) {
        if (it->second.isRegistered())
        count++;
    }
    return count;
}

Client* Server::findClientByNickname(const std::string& nickname) 
{
    for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
        if (it->second.getNickname() == nickname)
        return &(it->second);
    }
    return NULL;
}

// Removes a client from the server's client map and pollfds
void Server::removeClient(int fd) 
{
    _clients.erase(fd);
    for (size_t i = 0; i < _pollFds.size(); ++i) {
        if (_pollFds[i].fd == fd) {
            _pollFds.erase(_pollFds.begin() + i);
            break;
        }
    }
}
