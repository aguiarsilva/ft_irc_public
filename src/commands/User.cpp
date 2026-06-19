#include "../../inc/CommandHandler.hpp"

void CommandHandler::handleUser(Server& server, Client& client, std::istringstream& iss)
{
    (void) server; // Maybe delete
    std::string username, zeroChar, astericChar, realname;
    iss >> username >> zeroChar >> astericChar;
    std::getline(iss, realname);
    
    // Clean up the realname string
    if (!realname.empty() && realname[0] == ' ')
        realname = realname.substr(1);
    
    if (realname[0] != ':')
    {
        std::string msg = ":server 432 Erroneous USER command :real name is in wrong format -> missing ':' in the start\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    if (!realname.empty() && realname[0] == ':')
        realname = realname.substr(1);
    
    if (client.isRegistered())
    {
        std::string msg = "462 :You may not reregister\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        print_number_clients_registered(server);
        return;
    }

    if (!validateUser(client, username, zeroChar, astericChar, realname))
        return;
        
    if (!client.isAuthenticated())
    {
        std::string msg = "First, Authenticate with correct password\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    client.setUsername(username);
    client.incStage();
    std::cout << GREEN << "Client " << client.getSocketFd() - 3 << ": USER set! " << "(" << client.getStage() << "/3)\r\n" << RESET << std::endl;
    if (client.hasNickname() && client.isAuthenticated())
    {
        client.setRegistered();
        std::string msg = ":ircserver 001 " + client.getNickname() + " :Welcome to ft_IRC Network!\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        std::cout << "Client " << client.getSocketFd() - 3 << " registered\r\n" << RESET << std::endl;
    }
}

bool CommandHandler::validateUser(Client& client, std::string &username, std::string &zeroChar, std::string &astericChar, std::string &realname)
{    
    if (zeroChar.empty() || zeroChar != "0")
    {
        std::string msg = ":server 432 Erroneous USER command :0 char missing\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return (false);
    }
    if (astericChar.empty() || astericChar != "*")
    {
        std::string msg = ":server 432 Erroneous USER command :Asteric char missing\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return (false);
    }
    // if (realname[0] != ':')
    // {
    //     std::string msg = ":server 432 Erroneous USER command :real name is in wrong format -> missing ':' in the start\r\n";
    //     send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
    //     return (false);
    // }
    (void)username;
    (void)realname;
    return (true);
}
