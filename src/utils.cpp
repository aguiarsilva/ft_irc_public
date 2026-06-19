#include "../inc/utils.hpp"

int ft_atoi(const std::string& str)
{
    if (str.empty())
        throw std::runtime_error("Invalid input: empty string");
    
    // Handle leading zeros(but allow "0" itself)
    if (str.size() > 1 && str[0] == '0')
        throw std::runtime_error("Invalid input: leading zeros not allowed");

    std::istringstream iss(str);
    int result;

    if (!(iss >> result) || !iss.eof())
        throw std::runtime_error("Invalid port: not a number");
    return (result);
}

void handle_signal(int sig)
{
    std::cout << "\nReceived signal " << sig << ". Shutting down..." << std::endl;
    exit(0);
}

void printHelp(void)
{
    std::cout << "Usage: ./ircserv <port> <password>" << std::endl;
    std::cout << "Example ./ircserv 6667 mySecretPass" << std::endl;
    std::cout << std::endl;
    std::cout << "Notes:" << std::endl;
    std::cout << "  - <port> must be a number between 1024 and 65535." << std::endl;
    std::cout << "  - <password> is required for clients to connect." << std::endl;
    std::cout << "  - Use an IRC client (like irssi or HexChat) to test your server." << std::endl;
}

/* 
- Ports 0-1023 are "privileged" ports. Above 1023 are "user-available"
- 65535 is the max value for a 16-bit unsigned port number
*/
void validate_port(int port)
{
    if (port < 1024 || port > 65535)
        throw std::runtime_error("Invalid port: must be between 1024 and 65535");
}
