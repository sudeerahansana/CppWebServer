#pragma once

#include <webcore/net/BindingSocket.h>

namespace webcore::net
{
    class ListeningSocket : public BindingSocket
    {
    private:
        int m_backlog;  //Maximum number of pending connections for the listening socket
        int m_listenSocket;  //Socket descriptor for the listening socket

    public:
        //Constructor for ListeningSocket Class
        ListeningSocket(int domain, int service, int protocol, int port, u_long networkInterface, int backlog);
        void startListening();  //Function to start listening for incoming connections
    };
}

