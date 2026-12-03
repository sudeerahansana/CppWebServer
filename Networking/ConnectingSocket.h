#pragma once

#include <iostream>
#include "NetworkSocket.h"

namespace Networking
{
    class ConnectingSocket : public NetworkSocket
    {
        private:
            

        public:
            //Constructor
            ConnectingSocket(int domain, int service, int protocol, int port, u_long networkInterface);
                        
            //Virtual function from parent class to connect to a network.
            int networkConnect(int sock, const struct sockaddr_in& address) override;
    };
}
