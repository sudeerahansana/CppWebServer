#include <webcore/net/BindingSocket.h>

//Constructor for BindingSocket Class
webcore::net::BindingSocket::BindingSocket(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    bind(getAddress()); //Bind the socket to the specified address and port
}