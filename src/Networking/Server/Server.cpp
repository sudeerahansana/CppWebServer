#include "Server.h"

Networking::Server::Server(int domain, int service, int protocol, int port, u_long networkInterface, int bklg)
{
    m_listeningSocket = new ListeningSocket(domain, service, protocol, port, networkInterface, bklg);
}

Networking::ListeningSocket* Networking::Server::getListeningSocket()
{
    return m_listeningSocket;
}