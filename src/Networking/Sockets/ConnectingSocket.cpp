#include "ConnectingSocket.h"

//Constructor for ConnectingSocket Class
Networking::ConnectingSocket::ConnectingSocket(int domain, int service, int protocol, int port, u_long networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    //Establish Connection
    int connectResult = networkConnect(getSocket(), getAddress());
    testConnection(connectResult);
}

//Definition of networkConnect function for ConnectingSocket Class
int Networking::ConnectingSocket::networkConnect(int sock, const struct sockaddr_in& address) 
{
    return connect(sock, reinterpret_cast<const struct sockaddr*>(&address), sizeof(address));
}