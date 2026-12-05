#include "ListeningSocket.h"

Networking::ListeningSocket::ListeningSocket(int domain, int service, int protocol, int port, u_long networkInterface, int backlog)
    : BindingSocket(domain, service, protocol, port, networkInterface), m_backlog(backlog)
{
    startListening();
    testConnection(m_listenSocket);
}

void Networking::ListeningSocket::startListening()
{
    //Start listening for incoming connections
    m_listenSocket = listen(getSocket(), m_backlog);
}