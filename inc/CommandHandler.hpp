#ifndef COMMANDHANDLER_HPP
#define COMMANDHANDLER_HPP

#include "./Server.hpp"
#include "./Client.hpp"
#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>

class Server;
class Client;

class CommandHandler
{
    public:
        static void processCommand(Server &server, Client &client, const std::string &message);
        static int countNumberCommandArguments(std::istringstream &iss);
        static bool validateNumberArgs(Client& client, const std::string& rawCmd, int numberArgs);
        static bool validateMinimumNumberArgs(Client& client, const std::string& rawCmd, int numberParams);

    private:
        // === Pass ===
        static void handlePass(Server& server, Client& client, std::istringstream& iss);

        // === Nick ===
        static void handleNick(Server& server, Client& client, std::istringstream& iss);
        static bool validateNick(std::string &nickname);

        // === User ===
        static void handleUser(Server& server, Client& client, std::istringstream& iss);
        static bool validateUser(Client& client, std::string &username, std::string &zeroChar, std::string &astericChar, std::string &realname);

        // === Join ===
        static void handleJoin(Server& server, Client& client, std::istringstream& iss);

        // === Ping ===
        static void handlePing(Server& server, Client& client, std::istringstream& iss);
        static void handleKick(Server& server, Client& client, std::istringstream& iss);
        static void handlePrivmsg(Server& server, Client& client, std::istringstream& iss);
        static void handleInvite(Server& server, Client& client, std::istringstream& iss);
        static void handleTopic(Server& server, Client& client, std::istringstream& iss);
        static void handleQuit(Server& server, Client& client, std::istringstream& iss);
        static void handleList(Server& server, Client& client, std::istringstream& iss);
        static void handlePart(Server& server, Client& client, std::istringstream& iss);

        // === Mode ===
        static void handleNotice(Server& server, Client& client, std::istringstream& iss);
        static void handleMode(Server& server, Client &client, std::istringstream& iss);


        static void handleWho(Server& server, Client& client, std::istringstream& iss);
    };
    
    bool checkChannelExists(Server& server, const std::string& channelName, int clientFd);
    bool checkClientOnChannel(Channel* channel, int clientFd, const std::string& channelName);
    bool checkIsOperator(Channel* channel, int clientFd, const std::string& channelName);
    bool checkTargetExists(Server& server, const std::string& targetNick, int clientFd);
    void print_number_clients_registered(const Server& server);

#endif
