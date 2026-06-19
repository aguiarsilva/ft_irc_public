#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <unistd.h> // For close() in Destructor
#include <sys/socket.h> // For socket(). Also it defines 'struct sockaddr'
#include <netinet/in.h> // It defines 'struct sockaddr_in'
#include <fcntl.h> // For fcntl(), F_SETFL, O_NONBLOCK
#include <poll.h> // For 'struct pollfd'
#include <vector> // For std::vector
#include <map> // For std::map<>
#include <arpa/inet.h> // For inet_ntoa
#include <csignal> // -> For signal
#include <sys/types.h>
#include <cerrno> // For errno -> DELETE AFTER
#include "Colors.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <cstdio> // for perror()
#include <cstring> // for memset()
#include <algorithm> //for fill

#include "Channel.hpp"
#include "CommandHandler.hpp"

class Server
{
    private:
        int _port;
        std::string _password;
        int _serverSocketFd;
        static bool shutdownRequested;
        std::map<int, Client> _clients; // Map of client sockets
        std::vector<struct pollfd> _pollFds;
        std::map<std::string, Channel*> _channels; // Map of channel names -> Channel objects
        
    public:
        // === Canonical Form ===
        Server(); // Default Constructor
        Server(int port, std::string password); // Parametric Constructor
        Server(Server const &src); // Copy Constructor
        Server &operator=(Server const & src); // Copy Assignment Operator
        ~Server(); // Destructor
        
        // === Channels ===
        bool addClientToChannel(int clientSocket, const std::string &channelName);
        void broadcastToChannel(const std::string &channelName, const std::string &message, int exceptSocket = -1);
        Channel* createChannel(const std::string &name);
        std::map<std::string, Channel*> &getChannels();
        Channel* getChannel(const std::string &name);
        std::vector<std::string> getChannelsOfClient(int fd);
        std::string getNamesListForChannel(const std::string &channelName);
        Channel* findChannel(const std::string &name);
        bool removeChannel(const std::string &name);
        void removeClientFromChannel(int fd, const std::string& channelName);
        
        // === Clients ===
        int _acceptClient();
        int countRegisteredClients() const;
        void _disconnectClient(int fd);
        Client* findClientByNickname(const std::string &nickname);
        void _handleClientMessage(int fd);
        std::map<int, Client>& getAllClients() { return _clients; }
        void removeClient(int fd);
        
        // === File Descriptors ===
        void closeFds();
        
        // === Getters ===
        size_t  getClientCount() const;
        std::string getServerPassword() const;
        int getServerPort() const;
        
        // === Signals ===
        static void handle_signal(int signum);
        static volatile sig_atomic_t _stop;
        
        // === Socket Setup ===
        void _setupSocket();
        void run();

        // === Utils ===
        void print_number_clients_connected(const Server& server);
    };

std::string normalizeChannelName(const std::string& name);

#endif
    