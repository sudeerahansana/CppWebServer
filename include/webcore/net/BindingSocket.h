#pragma once

#include <webcore/net/NetworkSocket.h>
#include <cstdint>

namespace webcore::net
{
    class BindingSocket : public NetworkSocket
    {
        public:
            //Constructor
            BindingSocket(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface);
    };
}
