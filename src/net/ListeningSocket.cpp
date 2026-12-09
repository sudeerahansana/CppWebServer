#include "ListeningSocket.h"
using namespace std;

Networking::ListeningSocket::ListeningSocket(int domain, int service, int protocol, int port, u_long networkInterface, int backlog)
    : BindingSocket(domain, service, protocol, port, networkInterface), m_backlog(backlog)
{
    startListening();
    testConnection(m_listenSocket);
    cout << "Listening Socket Connection Successful!" << endl;
}

void Networking::ListeningSocket::startListening()
{
    //Start listening for incoming connections
    m_listenSocket = listen(getSocket(), m_backlog);
}