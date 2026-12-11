#pragma once

#include <webcore/net/NetworkSocket.h>
#include <cstdint>

namespace webcore::net
{
    class ConnectingSocket : public NetworkSocket
    {    
        public:
            //Constructor
            ConnectingSocket(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface);
    };
}
