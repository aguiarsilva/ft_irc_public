#include "../../inc/CommandHandler.hpp"

void CommandHandler::handleQuit(Server& server, Client& client, std::istringstream& iss)
{
    std::string quitMsg;
    std::getline(iss, quitMsg);
    if (!quitMsg.empty() && quitMsg[0] == ' ')
        quitMsg = quitMsg.substr(1);
    if (!quitMsg.empty() && quitMsg[0] == ':')
        quitMsg = quitMsg.substr(1);
    if (quitMsg.empty())
        quitMsg = "Client Quit";

    // Notify all channels
    std::vector<std::string> channels = server.getChannelsOfClient(client.getSocketFd());
    std::string fullQuitMsg = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost QUIT :" + quitMsg + "\r\n";
    for (size_t i = 0; i < channels.size(); ++i) {
        server.broadcastToChannel(channels[i], fullQuitMsg, client.getSocketFd());
        server.removeClientFromChannel(client.getSocketFd(), channels[i]);
    }
    // Optionally, send the quit message to the client as well
    send(client.getSocketFd(), fullQuitMsg.c_str(), fullQuitMsg.length(), 0);
    // Properly disconnect client from server (removes from all lists and closes socket)
    server._disconnectClient(client.getSocketFd());

    server.print_number_clients_connected(server);
}