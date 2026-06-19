#ifndef UTILS_HPP
#define UTILS_HPP

#include <sstream>
#include <string>
#include <stdexcept>
#include <iostream>
#include <csignal>
#include <cstdlib>

int     ft_atoi(const std::string& str);
void    handle_signal(int sig);
void    printHelp(void);
void    validate_port(int port);

#endif