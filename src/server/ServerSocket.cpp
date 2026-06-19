#include "../../inc/Server.hpp"

void Server::_setupSocket()
{
    // 1. Create socket
    _serverSocketFd = socket(AF_INET, SOCK_STREAM, 0); // -> create the server socket
    if (_serverSocketFd == -1)
        throw(std::runtime_error("Failed to create socket"));
    
    // 2. Set socket to non-blocking
    // By default, sockets are blocking
    if (fcntl(_serverSocketFd, F_SETFL, O_NONBLOCK) < 0)
        throw(std::runtime_error("Failed to set non-blocking mode"));
    
    // 3. Allow reusing address
    // It then reuse the same address(port) without waiting
    // By default, when a socket closes, the port remains in a TIME_WAIT
    // state for a while, preventing immediate reuse
    // SO_REUSEADDR is telling to the system that it allows
    // reusing the same address/port immediately
    int opt = 1;
    if (setsockopt(_serverSocketFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
        throw(std::runtime_error("Failed to set SO_REUSEADDR"));
    
    // 4. Bind to port
    struct sockaddr_in serverAddr;
    std::memset(&serverAddr, 0, sizeof(serverAddr)); // Ensure all fields are zeroed
    serverAddr.sin_family = AF_INET; // Set the address family to ipv4
    serverAddr.sin_port = htons(this->_port); // Convert the port to network byte order (big endian)
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Set the address to any local machine address
    
    if (bind(_serverSocketFd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) // bind the socket to the address
        throw(std::runtime_error("Failed to bind socket"));
    
    //5. Listen for connections and make the socket passive
    if (listen(_serverSocketFd, SOMAXCONN) < 0)
        throw(std::runtime_error("Failed to listen on socket"));
    
    //6. Add server socket to poll list
    struct pollfd pfd;
    pfd.fd = _serverSocketFd; // -> add the server socket to the pollfd
    pfd.events = POLLIN; // -> set the event to POLLIN for reading data
    pfd.revents = 0; // -> set the revents to 0
    _pollFds.push_back(pfd); // -> add the server socket to the pollfd

    std::cout << MAGENTA << "\nServer <" << _serverSocketFd - 2 << "> started on port " << _port << RESET << std::endl;

    print_number_clients_connected(*this);
}
