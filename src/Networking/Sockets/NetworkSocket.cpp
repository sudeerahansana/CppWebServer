#include "NetworkSocket.h"
using namespace std;

namespace Networking::Sockets::Detail {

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
                cout << "Cleaning up Winsock resources..." << endl;
                if (initialized_) {
                    WSACleanup();
                }
            }
    };
} // namespace Networking::Sockets::Detail


//Default Constructor for NetworkSocket Class
Networking::NetworkSocket::NetworkSocket(int domain, int type, int protocol, int port, u_long networkInterface)
{
    const auto& wsa = Sockets::Detail::WinsockGuard::instance();
    if (!wsa.isInitialized()) {
        m_sock = static_cast<int>(INVALID_SOCKET);
        cerr << "WSAStartup failed with error code: " << wsa.errorCode() << endl;
        exit(EXIT_FAILURE); //C++ runtime runs static/global destruction
    }

    //Define Address Structure for Socket Binding
    m_address.sin_family = domain;
    m_address.sin_port = htons(port); //htons() to consistent header interpretation across different Host CPU architectures (Little Endian vs Big Endian)
    m_address.sin_addr.s_addr = htonl(networkInterface);
    
    //Establish Socket
    m_sock = socket(domain, type, protocol);
    testConnection(m_sock);
}

//Test Connection Function to Check for Errors in Socket Creation and Connection
void Networking::NetworkSocket::testConnection(int connToTest)
{
    //Check if the socket or connection, created properly, if not print error and exit
    if (connToTest < 0)
    {
        #ifdef _WIN32
                int err = WSAGetLastError();
        #else
                int err = errno;
        #endif
        cerr << "Connection Failed. Error code: " << err << endl;
        exit(EXIT_FAILURE);
        //std::_Exit() or std::abort(), OS process teardown handles memory reclamation automatically.
        //stack unwinding and static destructors are skipped
    }
}

//Getters for NetworkSocket Class
struct sockaddr_in Networking::NetworkSocket::getAddress()
{
    return m_address;
}

int Networking::NetworkSocket::getSocket()
{
    return m_sock;
}

// In NetworkSocket implementation (.cpp)
void Networking::NetworkSocket::closeSocket()
{
    SOCKET rawSock = static_cast<SOCKET>(m_sock);
    if (rawSock != INVALID_SOCKET) {
        // 1. Unconnected/listening sockets may return WSAENOTCONN (10057) on shutdown().
        // 2. Not thread-safe if another thread uses/closes the socket concurrently or reuses the handle.
        // 3. Storing 64-bit SOCKET in a 32-bit int risks narrowing/truncation on 64-bit targets.
        // 4. Fails with WSANOTINITIALISED (10093) if ~WinsockGuard() runs before ~NetworkSocket().

        // Listening/unbound sockets may return WSAENOTCONN (10057) on shutdown; ignore if not connected.
        shutdown(rawSock, SD_BOTH);
        closesocket(rawSock);
        m_sock = static_cast<int>(INVALID_SOCKET);
    }
}

Networking::NetworkSocket::~NetworkSocket()
{
    closeSocket();
}