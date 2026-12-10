#include <webcore/net/ConnectingSocket.h>

//Constructor for ConnectingSocket Class
webcore::net::ConnectingSocket::ConnectingSocket(int domain, int service, int protocol, int port, u_long networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    connect(getAddress());
}