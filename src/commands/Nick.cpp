#include "../../inc/CommandHandler.hpp"

void CommandHandler::handleNick(Server& server, Client& client, std::istringstream& iss)
{
    std::string nickname;
    iss >> nickname;

    if (nickname.empty())
    {
        std::string msg = ":server 431 " + client.getNickname() + " :No nickname given\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    if (server.findClientByNickname(nickname))
    {
        std::string msg = ":server 433 " + client.getNickname() + " " + nickname + " :Nickname is already in use\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    if (!client.isAuthenticated())
    {
        std::string msg = ":server 464 " + client.getNickname() + " :Password required before setting nickname\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    if (!validateNick(nickname))
    {
        std::string msg = ":server 432 " + client.getNickname() + " " + nickname + " :Erroneous NICK command\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    client.setNickname(nickname);
    client.incStage();
    std::cout << GREEN << "Client " << client.getSocketFd() - 3 << ": NICK set! " << "(" << client.getStage() << "/3)\r\n" << RESET << std::endl;
    if (client.hasUsername() && client.isAuthenticated())
    {
        client.setRegistered();
        std::string msg = ":server 001 " + client.getNickname() + " :Welcome to ft_irc!\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        std::cout << "Client " << client.getSocketFd() - 3 << " registered!\r\n" << RESET << std::endl;

        print_number_clients_registered(server);
    }
}


bool CommandHandler::validateNick(std::string &nickname)
{
    // === Empty String ===
    if (nickname.empty())
        return(false);

    // === Forbidden Chars ===
    if (nickname.find_first_of(" ,*?!@") != std::string::npos)
        return(false);

    // === Forbidden Start Chars ===
    if (!nickname.empty() && (nickname[0] == '$' || nickname[0] == ':'))
        return (false);

    // === Forbidden Channel Type Chars ===
    if (!nickname.empty() && (nickname[0] == '#' || nickname[0] == '&'))
        return (false);

    // === Forbidden Channel Membership Prefix Chars ===
    if (!nickname.empty() && ((nickname[0] == '+' && nickname[1] == 'q')
        || (nickname[0] == '~' )
        || (nickname[0] == '+' && nickname[1] == 'a') 
        || (nickname[0] == '+' && nickname[1] == 'o')
        || (nickname[0] == '+' && nickname[1] == 'h') 
        || (nickname[0] == '%' )))
        return (false);

    // === Forbidden Multi-Prefix Chars ===
    if (nickname.find_first_of("#&~@%+$:") != std::string::npos)
        return(false);

    return (true);
}

