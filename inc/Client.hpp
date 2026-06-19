#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>
#include <sys/socket.h> // For send()
// #include <unistd.h> // For close()
#include <vector>
#include <queue>

class Client
{
    public:
        enum State { ACTIVE, STOPPED };
    private:
        int fd;
        int _socket_fd;
        std::string _ip;
        std::string _nickname;
        std::string _username;
        std::string _realname;
        bool _authenticated;
        std::string _messageBuffer; // to handle incomplete messages
        bool _hasNick;
        bool _hasUser;
        bool _registered;
        int _stage;
        State _state;
        std::queue<std::string> _msgQueue; // Standard containers automatically initialize itself

    public:
        // === Canonical Form ===
        Client(); // Default Constructor
        Client(int _socket_fd); // Parametric Constructor
        Client(Client const & src); // Copy Constructor
        Client & operator=(Client const & src); // Copy Assignment Operator
        ~Client(); // Destructor
        
        // === Getters ===
        int getFd() const;
        std::string getIP() const;
        std::string getNickname() const;
        int getSocketFd() const;
        int getStage() const;
        State getState() const;
        std::string getUsername() const;
        
        // === Setters ===
        void SetFd(int fd){fd = fd;}
        void setIpAdd(std::string ipadd) {_ip = ipadd;}
        void setNickname(const std::string &nickname);
        void setRegistered();
        void setState(State s) { _state = s; }
        void setUsername(const std::string &username);
        
        // === Checks ===
        void setAuthenticate();
        bool isAuthenticated() const;
        bool hasCompletedRegistration() const;
        bool hasUsername() const;
        bool hasNickname() const;
        bool isRegistered() const;
        
        // === Messages Handling ===
        void appendToBuffer(const std::string &data);
        void bufferMessage(const std::string& msg) { _msgQueue.push(msg); }
        void flushBuffer();
        std::vector<std::string> getCompleteMessages();
        
        // === Utils ===
        void incStage();
    };
    
    #endif
