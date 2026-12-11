#include <webcore/server/Server.h>

webcore::server::Server::Server(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface, int bklg)
{
    m_listeningSocket = new webcore::net::ListeningSocket(domain, service, protocol, port, networkInterface, bklg);
}

webcore::net::ListeningSocket* webcore::server::Server::getListeningSocket()
{
    return m_listeningSocket;
}