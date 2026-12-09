#include <webcore/net/BindingSocket.h>
#include <iostream>

//Constructor for BindingSocket Class
webcore::net::BindingSocket::BindingSocket(int domain, int service, int protocol, int port, u_long networkInterface)
    : NetworkSocket(domain, service, protocol, port, networkInterface) 
{
    //Establish Connection
    int bindResult = networkConnect(getSocket(), getAddress());
    testConnection(bindResult);
    std::cout << "Binding Socket Connection Successful!" << std::endl;
}

//Definition of networkConnect function for BindingSocket Class
int webcore::net::BindingSocket::networkConnect(native_handle_t  sockFd, const struct sockaddr_in& address) 
{
    int opt = 1;
    int optResult = setsockopt(sockFd,
        SOL_SOCKET,
        SO_EXCLUSIVEADDRUSE,
        reinterpret_cast<const char*>(&opt),
        static_cast<int>(sizeof(opt))
    );
    testConnection(optResult);

    //C style cast, because pointers to distinct struct types are not implicitly convertible to each other
    //sockaddr_in -> sockaddr
    //return bind(sock, (struct sockaddr*)&address, sizeof(address));

    //Modern C++ style cast
    return bind(sockFd, reinterpret_cast<const struct sockaddr*>(&address), sizeof(address));
    //returns 0 on success, or -1 on failure.
    
    //In socket programming, we rarely fill in `struct sockaddr` by hand because 
    //packing a port and 32-bit IPv4 address into a raw char sa_data[14] buffer is error-prone. 
    //Instead:Fill struct sockaddr_in using its named fields (sin_family, sin_port, sin_addr).
    //and Pass &addr cast to const struct sockaddr* along with sizeof(addr) so the kernel reads the family first 
    //and interprets the rest according to that protocol.
}