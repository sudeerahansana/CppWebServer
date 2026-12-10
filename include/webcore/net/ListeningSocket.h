#pragma once

#include <webcore/net/BindingSocket.h>

namespace webcore::net
{
    class ListeningSocket : public BindingSocket
    {

    public:
        //Constructor for ListeningSocket Class
        ListeningSocket(int domain, int service, int protocol, int port, u_long networkInterface, int backlog);
    };
}

