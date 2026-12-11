#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstdint>

namespace webcore::net
{
    using native_handle_t = SOCKET; //when we later support Linux, only this alias changes (int on POSIX), and the rest of the code keeps working.
    inline constexpr native_handle_t invalid_handle = INVALID_SOCKET;
    class NetworkSocket
    {
        private:
            //Member Variables
            struct sockaddr_in m_address {};  //Type [struct sockaddr_in] for C compatibility 
            native_handle_t m_sock = invalid_handle;   // initialized in-class

            //Member Functions
            void closeSocket() noexcept;
            void throwIfSocketError(int result) const;

        public:
            //Constructor
            NetworkSocket(int domain, int type, int protocol, std::uint16_t port, std::uint32_t networkInterface);
            
            NetworkSocket(const NetworkSocket&) = delete;
            NetworkSocket& operator=(const NetworkSocket&) = delete;

            NetworkSocket(NetworkSocket&& other) noexcept;
            NetworkSocket& operator=(NetworkSocket&& other) noexcept;

            virtual ~NetworkSocket();

            void bind(const sockaddr_in& address);
            void listen(int backlog);
            void connect(const sockaddr_in& address);
            
            //Getters
            [[nodiscard]] native_handle_t getSocket() const noexcept;
            [[nodiscard]] const sockaddr_in& getAddress() const noexcept;
    };
}
