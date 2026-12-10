#pragma once

#include <webcore/net/NetworkSocket.h>

namespace webcore::net
{
    class BindingSocket : public NetworkSocket
    {
        public:
            //Constructor
            BindingSocket(int domain, int service, int protocol, int port, u_long networkInterface);
    };
}
