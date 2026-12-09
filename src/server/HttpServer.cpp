#include "HttpServer.h"
using namespace std;

Networking::HttpServer::HttpServer(int domain, int service, int protocol, int port, u_long networkInterface, int bklg)
    : Server(domain, service, protocol, port, networkInterface, bklg) 
{
    launch();
}

void Networking::HttpServer::accepter()
{
    struct sockaddr_in address=getListeningSocket()->getAddress();
    int addrlen = sizeof(address);
    //Accept incoming connection
    m_newSocket = accept(getListeningSocket()->getSocket(), reinterpret_cast<struct sockaddr*>(&address),  reinterpret_cast<socklen_t*>(&addrlen));
    recv(m_newSocket, m_buffer, sizeof(m_buffer), 0);
}

void Networking::HttpServer::handler()
{
    //Handle incoming request
    cout << "Incoming Request: " << endl;
    cout << m_buffer << endl;
}

void Networking::HttpServer::responder()
{
    //Send response back to client
    const char* httpResponse = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 13\r\n\r\nHello, World!";
    send(m_newSocket, httpResponse, strlen(httpResponse), 0);
    closesocket(m_newSocket);
}

void Networking::HttpServer::launch()
{
    cout << "HTTP Server is running..." << endl;
    while (true)
    {
        accepter();
        handler();
        responder();
    }
}