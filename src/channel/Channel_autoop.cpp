#include "../../inc/Channel.hpp"
#include <algorithm>

void Channel::autoAssignOperator()
{
    if (_operators.empty() && !_clients.empty()) {
        // Assign operator to the first client in the channel
        int newOp = _clients.begin()->first;
        addOperator(newOp);
        // Optionally, send a MODE message to channel to notify clients
        std::string modeMsg = ":server MODE " + _name + " +o " + _clients.begin()->second->getNickname() + "\r\n";
        broadcastMessage(modeMsg, -1);
    }
}
