#pragma once

#include <webcore/net/NetworkSocket.h>

namespace webcore::net
{
    class ConnectingSocket : public NetworkSocket
    {    
        public:
            //Constructor
            ConnectingSocket(int domain, int service, int protocol, int port, u_long networkInterface);
                        
            //Virtual function from parent class to connect to a network.
            int networkConnect(native_handle_t  sock, const struct sockaddr_in& address) override;
    };
}
