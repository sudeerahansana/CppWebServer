#pragma once

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

namespace Networking
{
    class NetworkSocket
    {
        private:
            struct sockaddr_in address;  //Type [struct sockaddr_in] for C compatibility 
            int sock;
            int connection;

        public:
            //Constructor
            NetworkSocket(int domain, int type, int protocol, int port, u_long networkInterface);
            
            //Virtual Function to connect to a network.
            virtual int networkConnect(int sock, const struct sockaddr_in& address) = 0;
            
            void testConnection(int connToTest);

            //Getters
            struct sockaddr_in getAddress();
            int getSocket();
            int getConnection();

            //Setters
            void setConnection(int conn);
    };
}
