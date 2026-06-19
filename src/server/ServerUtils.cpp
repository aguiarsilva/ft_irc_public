#include "../../inc/Server.hpp"

// Utility function to normalize channel names to lowercase (IRC channel names are case-insensitive)
std::string normalizeChannelName(const std::string& name) 
{
    std::string norm = name;
    for (size_t i = 0; i < norm.size(); ++i)
        norm[i] = std::tolower(norm[i]);
    return norm;
}

void Server::print_number_clients_connected(const Server& server)
{
    std::cout << "\n  -------------------         " << std::endl;
    std::cout << " # Clients Connected: " << server.getClientCount() << std::endl;
    std::cout << "  -------------------         \n" << std::endl;
}
