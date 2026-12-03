#include "NetworkSocket.h"

//Default Constructor for NetworkSocket Class
Networking::NetworkSocket::NetworkSocket(int domain, int type, int protocol, int port, u_long networkInterface)
{
    //Define Address Structure for Socket Binding
    address.sin_family = domain;
    address.sin_port = htons(port); //htons() to consistent header interpretation across different Host CPU architectures (Little Endian vs Big Endian)
    address.sin_addr.s_addr = htonl(networkInterface);
    
    //Establish Socket
    sock = socket(domain, type, protocol);
    testConnection(sock);
}

//Test Connection Function to Check for Errors in Socket Creation and Connection
void Networking::NetworkSocket::testConnection(int connToTest)
{
    //Check if the socket or connection, created properly, if not print error and exit
    if (connToTest < 0)
    {
        perror("Connection Failed");
        exit(EXIT_FAILURE);
    }
}

//Getters for NetworkSocket Class
struct sockaddr_in Networking::NetworkSocket::getAddress()
{
    return address;
}

int Networking::NetworkSocket::getSocket()
{
    return sock;
}

int Networking::NetworkSocket::getConnection()
{
    return connection;
}

//Setters for NetworkSocket Class
void Networking::NetworkSocket::setConnection(int conn)
{
    connection = conn;
}