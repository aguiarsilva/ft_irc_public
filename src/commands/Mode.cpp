
#include "../../inc/CommandHandler.hpp"

/*
    Command: MODE
        Parameters: <target> [<modestring> [<mode arguments>...]]

    Channel modes  
    Parameters: <channel> {[+|-]|o|p|s|i|t|n|b|v} [<limit>] [<user>] [<ban mask>]
    It allows both usernames and channels to have their mode changed

        Flags:
            o - give/take channel operator privileges;
            i - invite-only channel flag;
                ERR_INVITEONLYCHAN (473)
            l - set the user limit to channel;
            t - topic settable by channel operator only flag;
            k - set a channel key (password).

    Numerics returned:
        403 - ERR_NOSUCHCHANNEL
        324 - RPL_CHANNELMODEIS 
        329 - RPL_CREATIONTIME
        482 - ERR_CHANOPRIVSNEEDED
*/

void CommandHandler::handleMode(Server& server, Client& client, std::istringstream& iss)
{
    std::string channelName, modeStr, targetNick;

    iss >> channelName >> modeStr >> targetNick;
    if (channelName.empty())
    {
        std::string msg = "461 MODE :Not enough parameters\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    Channel* channel = server.getChannel(channelName);
    if (!channel)
    {
        std::string msg = "403 <" + client.getNickname() + "> <" + channelName + ">"+ " :No such channel\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    if (modeStr.empty())
    {
        std::string modes = channel->getModeString();
        std::string msg = ":server 324 " + client.getNickname() + " " + channelName + " " + modes + "\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    if (!channel->isOperator(client.getSocketFd()))
    {
        std::string msg = "482 " + channelName + " :You're not channel operator\r\n";
        send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        return;
    }

    char sign = '+';
    for (size_t i = 0; i < modeStr.size(); ++i)
    {
        char mode = modeStr[i];
        if (mode == '+' || mode == '-')
        {
            sign = mode;
            continue;
        }

        if (mode == 'i')
            channel->setInviteOnly(sign == '+');
        else if (mode == 't')
            channel->setTopicRestricted(sign == '+');
        else if (mode == 'o')
        {
            if (targetNick.empty())
            {
                std::string msg = "461 MODE :Not enough parameters for +o/-o\r\n";
                send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
                return;
            }

            Client* targetClient = server.findClientByNickname(targetNick);
            if (!targetClient || !channel->hasClient(targetClient->getSocketFd())) {
                std::string msg = "441 " + targetNick + " " + channelName + " :They aren't on that channel\r\n";
                send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
                return;
            }

            if (sign == '+')
                channel->addOperator(targetClient->getSocketFd());
            else
                channel->removeOperator(targetClient->getSocketFd());
        }
        else if (mode == 'l')
        {
            if (sign == '+')
            {
                if (targetNick.empty() || !std::isdigit(targetNick[0])) 
                {
                std::string msg = "461 MODE :Need a parameter for +l\r\n";
                send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
                return;
                }
                channel->setUsrLimit(std::atoi(targetNick.c_str()));
            }
            else 
            {
                channel->removeUserLimit();
            }
        }
        else if (mode == 'k')
        {
            if (sign == '+')
            {
                if (targetNick.empty())
                {
                    std::string msg = "461 MODE :Need a parameter for +k\r\n";
                    send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
                    return;
                }
                channel->setPassword(targetNick);
            }
            else
            {
                channel->removePassword();
            }
        }
        else
        {
            std::string msg = "472 " + std::string(1, mode) + " :is unknown mode char\r\n";
            send(client.getSocketFd(), msg.c_str(), msg.length(), 0);
        }
    }

    std::string modeReply = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost MODE " + channelName + " " + modeStr;
    if (!targetNick.empty())
        modeReply += " " + targetNick;
    modeReply += "\r\n";
    server.broadcastToChannel(channelName, modeReply, -1);
}
