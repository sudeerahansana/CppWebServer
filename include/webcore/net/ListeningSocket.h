#pragma once

#include <webcore/net/BindingSocket.h>
#include <cstdint>

namespace webcore::net
{
    class ListeningSocket : public BindingSocket
    {

    public:
        //Constructor for ListeningSocket Class
        ListeningSocket(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface, int backlog);
    };
}

