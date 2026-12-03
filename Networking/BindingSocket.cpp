#include "BindingSocket.h"

//Constructor for BindingSocket Class
Networking::BindingSocket::BindingSocket(int domain, int service, int protocol, int port, u_long networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    //Establish Connection
    setConnection(networkConnect(getSocket(), getAddress()));
    testConnection(getConnection());
}

//Definition of networkConnect function for BindingSocket Class
int Networking::BindingSocket::networkConnect(int sock, const struct sockaddr_in& address) 
{
    //C style cast, because pointers to distinct struct types are not implicitly convertible to each other
    //sockaddr_in -> sockaddr
    //return bind(sock, (struct sockaddr*)&address, sizeof(address));

    //Modern C++ style cast
    return bind(sock, reinterpret_cast<const struct sockaddr*>(&address), sizeof(address));

    //In socket programming, we rarely fill in `struct sockaddr` by hand because 
    //packing a port and 32-bit IPv4 address into a raw char sa_data[14] buffer is error-prone. 
    //Instead:Fill struct sockaddr_in using its named fields (sin_family, sin_port, sin_addr).
    //and Pass &addr cast to const struct sockaddr* along with sizeof(addr) so the kernel reads the family first 
    //and interprets the rest according to that protocol.
}