#pragma once

#include <webcore/net/NetworkSocket.h>

namespace webcore::net
{
    class ConnectingSocket : public NetworkSocket
    {    
        public:
            //Constructor
            ConnectingSocket(int domain, int service, int protocol, int port, u_long networkInterface);
    };
}
