#include <webcore/net/ConnectingSocket.h>

//Constructor for ConnectingSocket Class
webcore::net::ConnectingSocket::ConnectingSocket(int domain, int service, int protocol, int port, u_long networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    //Establish Connection
    int connectResult = networkConnect(getSocket(), getAddress());
    testConnection(connectResult);
}

//Definition of networkConnect function for ConnectingSocket Class
int webcore::net::ConnectingSocket::networkConnect(native_handle_t  sockFd, const struct sockaddr_in& address) 
{
    return connect(sockFd, reinterpret_cast<const struct sockaddr*>(&address), sizeof(address));
}