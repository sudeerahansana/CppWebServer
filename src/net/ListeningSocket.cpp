#include <webcore/net/ListeningSocket.h>

webcore::net::ListeningSocket::ListeningSocket(int domain, int service, int protocol, int port, u_long networkInterface, int backlog)
    : BindingSocket(domain, service, protocol, port, networkInterface)
{
    listen(backlog); 
}