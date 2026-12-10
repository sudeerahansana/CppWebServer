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
            //Member Variables
            struct sockaddr_in m_address;  //Type [struct sockaddr_in] for C compatibility 
            native_handle_t m_sock = invalid_handle;   // initialized in-class

            //Member Functions
            void closeSocket();

        public:
            //Constructor
            NetworkSocket(int domain, int type, int protocol, int port, u_long networkInterface);
            
            NetworkSocket(const NetworkSocket&) = delete;
            NetworkSocket& operator=(const NetworkSocket&) = delete;

            NetworkSocket(NetworkSocket&& other) noexcept;
            NetworkSocket& operator=(NetworkSocket&& other) noexcept;

            virtual ~NetworkSocket();

            //Virtual Function to connect to a network.
            virtual int networkConnect(native_handle_t  sock, const struct sockaddr_in& address) = 0;
            
            //Member Functions
            void testConnection(int connToTest); //Better to call right after socket operation to check for errors in socket creation and connection

            //Getters
            struct sockaddr_in getAddress();
            native_handle_t  getSocket();
    };
}
