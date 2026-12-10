#include <webcore/net/NetworkSocket.h>
#include <iostream>
#include <system_error>
#include <utility>

namespace webcore::net::detail {

    class WinsockGuard {
        public:
            // Prevent copying a WinsockGuard instance by value
            // Avoid duplicate WSACleanup() calls when temporary copies go out of scope
            WinsockGuard(const WinsockGuard&) = delete;

            // Disallow assigning one WinsockGuard over another
            // Keep global Winsock lifetime tied to a single non-copyable guard instance
            WinsockGuard& operator=(const WinsockGuard&) = delete;

            static WinsockGuard& instance() {
                static WinsockGuard guard;
                return guard;
            }

            bool isInitialized() const noexcept {
                return initialized_;
            }

            int errorCode() const noexcept {
                return errorCode_;
            }

        private:
            WSADATA wsaData_{};
            int errorCode_ = 0;
            bool initialized_ = false;

            WinsockGuard() {
                errorCode_ = WSAStartup(MAKEWORD(2, 2), &wsaData_);
                initialized_ = (errorCode_ == 0);
            }

            ~WinsockGuard() {
                std::cout << "Cleaning up Winsock resources..." << std::endl;
                if (initialized_) {
                    WSACleanup();
                }
            }
    };
} // namespace webcore::net::detail


//Default Constructor for NetworkSocket Class
webcore::net::NetworkSocket::NetworkSocket(int domain, int type, int protocol, int port, u_long networkInterface)
{
    const auto& wsa = detail::WinsockGuard::instance();
    if (!wsa.isInitialized()) {
        throw std::system_error(wsa.errorCode(), std::system_category(), "WSAStartup failed");
    }

    //Define Address Structure for Socket Binding
    m_address.sin_family = domain;
    m_address.sin_port = htons(port); //htons() to consistent header interpretation across different Host CPU architectures (Little Endian vs Big Endian)
    m_address.sin_addr.s_addr = htonl(networkInterface);
    
    //Establish Socket
    m_sock = socket(domain, type, protocol);
    if (m_sock == invalid_handle) {
        throw std::system_error(WSAGetLastError(), std::system_category(), "socket creation failed");
    }
}

webcore::net::NetworkSocket::NetworkSocket(NetworkSocket&& other) noexcept
    : m_address(other.m_address),
      m_sock(std::exchange(other.m_sock, invalid_handle)) //sets other.m_sock to invalid_handle and returns the old value of invalid_handle
{
}

webcore::net::NetworkSocket& webcore::net::NetworkSocket::operator=(NetworkSocket&& other) noexcept
{
    if (this != &other)
    {
        closeSocket();                                   // release what we own first
        m_address = other.m_address;
        m_sock = std::exchange(other.m_sock, invalid_handle);
    }
    return *this;
}

void webcore::net::NetworkSocket::bind(const sockaddr_in& address)
{
    int opt = 1;
    throwIfSocketError(setsockopt(m_sock, SOL_SOCKET, SO_EXCLUSIVEADDRUSE,
                              reinterpret_cast<const char*>(&opt), static_cast<int>(sizeof(opt))));
    throwIfSocketError(::bind(m_sock, reinterpret_cast<const sockaddr*>(&address),
                          static_cast<int>(sizeof(address))));
}

void webcore::net::NetworkSocket::listen(int backlog)
{
    throwIfSocketError(::listen(m_sock, backlog));
}

void webcore::net::NetworkSocket::connect(const sockaddr_in& address)
{
    throwIfSocketError(::connect(m_sock, reinterpret_cast<const sockaddr*>(&address),
                             static_cast<int>(sizeof(address))));
}

//Test Connection Function to Check for Errors in Socket Creation and Connection
void webcore::net::NetworkSocket::throwIfSocketError(int result) const
{
    //Check if the socket or connection, created properly, if not print error and exit
    if (result < 0)
    {
        #ifdef _WIN32
                int err = WSAGetLastError();
        #else
                int err = errno;
        #endif
        throw std::system_error(err, std::system_category(), "socket operation failed");

        //std::_Exit() or std::abort(), OS process teardown handles memory reclamation automatically.
        //stack unwinding and static destructors are skipped
    }
}

//Getters for NetworkSocket Class
const sockaddr_in& webcore::net::NetworkSocket::getAddress() const noexcept { return m_address; }

// The return type is written as webcore::net::native_handle_t (not just native_handle_t)
// because the compiler reads the return type BEFORE it sees "webcore::net::NetworkSocket::".
// Class/namespace scope only starts at the qualified name, so an unqualified
// return type would be looked up in the global namespace and not found.
webcore::net::native_handle_t webcore::net::NetworkSocket::getSocket() const noexcept { return m_sock; }


// In NetworkSocket implementation (.cpp)
void webcore::net::NetworkSocket::closeSocket()
{
    /* SOCKET rawSock = static_cast<SOCKET>(m_sock);
    if (rawSock != INVALID_SOCKET) {
        // 1. Unconnected/listening sockets may return WSAENOTCONN (10057) on shutdown().
        // 2. Not thread-safe if another thread uses/closes the socket concurrently or reuses the handle.
        // 3. Fails with WSANOTINITIALISED (10093) if ~WinsockGuard() runs before ~NetworkSocket().

        // Listening/unbound sockets may return WSAENOTCONN (10057) on shutdown; ignore if not connected.
        shutdown(rawSock, SD_BOTH);
        closesocket(rawSock);
        m_sock = static_cast<int>(INVALID_SOCKET);
    } */

    if (m_sock != invalid_handle) {
        shutdown(m_sock, SD_BOTH);
        closesocket(m_sock);
        m_sock = invalid_handle;
    }
}

webcore::net::NetworkSocket::~NetworkSocket()
{
    closeSocket();
}