#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>

namespace webcore::net
{
    using native_handle_t = SOCKET; //when we later support Linux, only this alias changes (int on POSIX), and the rest of the code keeps working.
    inline constexpr native_handle_t invalid_handle = INVALID_SOCKET;
    class NetworkSocket
    {
        private:
            struct sockaddr_in m_address;  //Type [struct sockaddr_in] for C compatibility 
            native_handle_t m_sock = invalid_handle;   // initialized in-class
            void closeSocket();

        public:
            //Constructor
            NetworkSocket(int domain, int type, int protocol, int port, u_long networkInterface);
            //Virtual Function to connect to a network.
            virtual int networkConnect(native_handle_t  sock, const struct sockaddr_in& address) = 0;
            void testConnection(int connToTest); //Better to call right after socket operation to check for errors in socket creation and connection
            virtual ~NetworkSocket();
            

            //The compiler can still generate implicit copy operations unless a move operation is declared
            NetworkSocket(const NetworkSocket&) = delete;
            NetworkSocket& operator=(const NetworkSocket&) = delete;

            //Getters
            struct sockaddr_in getAddress();
            native_handle_t  getSocket();
    };
}
