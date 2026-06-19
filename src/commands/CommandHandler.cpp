#include "../../inc/CommandHandler.hpp"


void CommandHandler::processCommand(Server& server, Client& client, const std::string& rawCmd)
{
    std::istringstream iss(rawCmd);
    std::string command;
    iss >> command;

    // Convert to uppercase (IRC commands are case-insensitive)
    for (size_t i = 0; i < command.size(); ++i)
    {
        command[i] = std::toupper(command[i]); // do in c++ way
    }

    std::istringstream testiss(rawCmd);
    if (command == "PASS")
    {
        if (!validateNumberArgs(client, rawCmd, 2))
            return;
        handlePass(server, client, iss);
    }
    else if (command == "NICK")
    {
        if (!validateNumberArgs(client, rawCmd, 2))
            return;
        handleNick(server, client, iss);
    }
    else if (command == "USER")
    {
        if (!validateMinimumNumberArgs(client, rawCmd, 5))
            return;
        handleUser(server, client, iss);
    }
    else if (command == "JOIN")
        handleJoin(server, client, iss);
    else if (command == "PING")
        handlePing(server, client, iss);
    else if (command == "KICK")
        handleKick(server, client, iss);
    else if (command == "PRIVMSG")
        handlePrivmsg(server, client, iss);
    else if (command == "INVITE")
        handleInvite(server, client, iss);
    else if (command == "TOPIC")
        handleTopic(server, client, iss);
    else if (command == "QUIT" || command == "EXIT")
        handleQuit(server, client, iss);
    else if (command == "MODE")
        handleMode(server, client, iss);
    else if (command == "LIST")
        handleList(server, client, iss);
    else if (command == "WHO")
        handleWho(server, client, iss);
    else if (command == "PART")
        handlePart(server, client, iss);
    else if (command == "NOTICE")
        handleNotice(server, client, iss);
    else
    {
        std::string msg;
        msg = "421 ";
        msg += command;
        msg += " :Unknown command\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        std::cout << RED << msg << RESET << std::endl;
    }
}

int CommandHandler::countNumberCommandArguments(std::istringstream &iss)
{
    std::string arg;
    int count = 0;

    while(iss >> arg)
    {
        ++count;
    }
    return (count);
}

bool CommandHandler::validateNumberArgs(Client& client, const std::string& rawCmd, int numberParams)
{
    std::istringstream iss(rawCmd);
    int numberArgs = countNumberCommandArguments(iss);
    if (numberArgs != numberParams)
    {
        std::string msg = ":server 461 " + client.getNickname() + " :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        std::cout << RED << msg << RESET << std::endl;
        return (false);
    }
    return (true);
}


bool CommandHandler::validateMinimumNumberArgs(Client& client, const std::string& rawCmd, int numberParams)
{
    std::istringstream iss(rawCmd);
    int numberArgs = countNumberCommandArguments(iss);
    if (numberArgs < numberParams)
    {
        std::string msg = ":server 461 " + client.getNickname() + " :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        std::cout << RED << msg << RESET << std::endl;
        return (false);
    }
    return (true);
}
