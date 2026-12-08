#pragma once

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

namespace Networking
{
    class NetworkSocket
    {
        private:
            struct sockaddr_in m_address;  //Type [struct sockaddr_in] for C compatibility 
            int m_sock;
            void closeSocket();

        public:
            //Constructor
            NetworkSocket(int domain, int type, int protocol, int port, u_long networkInterface);
            //Virtual Function to connect to a network.
            virtual int networkConnect(int sock, const struct sockaddr_in& address) = 0;
            void testConnection(int connToTest); //Better to call right after socket operation to check for errors in socket creation and connection
            virtual ~NetworkSocket();
            

            //The compiler can still generate implicit copy operations unless a move operation is declared
            NetworkSocket(const NetworkSocket&) = delete;
            NetworkSocket& operator=(const NetworkSocket&) = delete;

            //Getters
            struct sockaddr_in getAddress();
            int getSocket();
    };
}
