#include <webcore/net/BindingSocket.h>
#include <iostream>

//Constructor for BindingSocket Class
webcore::net::BindingSocket::BindingSocket(int domain, int service, int protocol, int port, u_long networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    bind(getAddress()); //Bind the socket to the specified address and port
}