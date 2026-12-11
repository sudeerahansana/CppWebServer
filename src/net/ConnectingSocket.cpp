#include <webcore/net/ConnectingSocket.h>

//Constructor for ConnectingSocket Class
webcore::net::ConnectingSocket::ConnectingSocket(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    connect(getAddress());
}