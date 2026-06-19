#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "Client.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <sys/socket.h>
#include <vector>

class Channel
{
    private:
        std::string _name;
        std::string _topic;
        std::string _password;
        std::map<int, Client*> _clients;
        std::vector<int> _operators;
        std::set<int> _invitedClients;
        bool _inviteOnlyChannel;
        int _channelUsrLimit;
        bool _limitSet;
        bool _topicRestricted;

    public:
        // === Canonical Form ===
        Channel(); // Default Constructor
        Channel(const std::string &name); // Parametric Constructor
        Channel(const Channel &obj); // Copy Constructor
        Channel &operator=(const Channel &other); // Copy Assignment Operator
        ~Channel(); // Destructor

        // === Getters ===
        const std::string &getName() const;
        std::map<int, Client*> &getClients();
        std::string getMembersList() const;
        std::string getModeString() const;
        const std::string &getTopic() const;
        int getUsrLimit() const;

        // === Checks ===
        bool checkPassword(const std::string &password) const;
        bool hasClient(int clientSocket) const;
        bool hasPassword() const;
        bool isEmpty() const;
        bool isInviteOnly() const;
        bool isInvited(int clientFd) const;
        bool isOperator(int clientSocket) const;

        // === Setters ===
        void setInviteOnly(bool inviteOnly);
        void setPassword(const std::string &password);
        void setTopic(const std::string &topic);
        void setTopicRestricted(bool restricted);
        void setUsrLimit(int limit);
        
        // === Unsetters ===
        bool removeClient(int clientSocket);
        void removeOperator(int clientSocket);
        void removePassword(void);
        void removeUserLimit(void);

        // === Utils ===
        bool addClient(Client *client);
        void addOperator(int clientSocket);
        void broadcastMessage(const std::string &message, int exceptSocket = -1);
        void inviteClient(int clientFd);
        void sendMessage(const std::string &message, int socket);
        void autoAssignOperator();
};

#endif
