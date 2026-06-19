#include "../../inc/Server.hpp"

void Server::closeFds(void)
{
    std::string quit_msg = " :Server was shut down.\r\n";

    for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        int fd = it->first;
        if (fd >= 0)
        {
            send(fd, quit_msg.c_str(), quit_msg.length(), 0);
            shutdown(fd, SHUT_RDWR);
            close(fd);

            int clientNumber = fd - 3;
            std::cout << RED << "Client <" << clientNumber << "> Disconnected" << RESET << std::endl;
        }
    }
    _clients.clear();
    _pollFds.clear();

    if (_serverSocketFd >= 0)
    {
        shutdown(_serverSocketFd, SHUT_RDWR);
        close(_serverSocketFd);
        int serverFdNumber = _serverSocketFd - 2;
        std::cout << BG_RED << "Server <" << serverFdNumber << "> Disconnected" << RESET << std::endl;
    }
}
