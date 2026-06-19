#include "../inc/Header.hpp"

int main(int argc, char *argv[])
{
    try
    {
        if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "--h"))
            return (printHelp(), 0);
        if (argc != 3)
            return (std::cerr << "Insert two arguments: <port> <password>!" << std::endl, 1);
        int port = ft_atoi(argv[1]);
        validate_port(port);
        std::string password = argv[2];
        Server server(port, password);
        signal(SIGINT, Server::handle_signal);
        signal(SIGQUIT, Server::handle_signal);
        server.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return (1);
    }
    return (0);
}
