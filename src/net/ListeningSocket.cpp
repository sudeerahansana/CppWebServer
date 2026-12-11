#include <webcore/net/ListeningSocket.h>

webcore::net::ListeningSocket::ListeningSocket(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface, int backlog)
    : BindingSocket(domain, service, protocol, port, networkInterface)
{
    listen(backlog); 
}