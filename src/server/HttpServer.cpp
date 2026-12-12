#include <webcore/server/HttpServer.h>
#include <iostream>
#include <cstring>

webcore::server::HttpServer::HttpServer(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface, int bklg)
    : Server(domain, service, protocol, port, networkInterface, bklg) 
{}

void webcore::server::HttpServer::accepter()
{
    struct sockaddr_in address=getListeningSocket().getAddress();
    int addrlen = sizeof(address);
    //Accept incoming connection
    m_newSocket = accept(getListeningSocket().getSocket(), reinterpret_cast<struct sockaddr*>(&address),  reinterpret_cast<socklen_t*>(&addrlen));
    if (m_newSocket == webcore::net::invalid_handle)
        return;   // transient failure, launch() will skip this round

    const int received = recv(m_newSocket, m_buffer, static_cast<int>(sizeof(m_buffer)) - 1, 0);
    m_buffer[received > 0 ? received : 0] = '\0';    
}

void webcore::server::HttpServer::handler()
{
    //Handle incoming request
    std::cout << "Incoming Request: " << std::endl;
    std::cout << m_buffer << std::endl;
}

void webcore::server::HttpServer::responder()
{
    const std::string body = "Hello, World!";
    const std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: " + std::to_string(body.size()) + "\r\n"
        "\r\n" + body;

    send(m_newSocket, response.data(), static_cast<int>(response.size()), 0);
    closesocket(m_newSocket);
}

void webcore::server::HttpServer::launch()
{
    std::cout << "HTTP Server is running..." << std::endl;
    while (true)
    {
        accepter();
        if (m_newSocket == webcore::net::invalid_handle)
            continue;
        handler();
        responder();
    }
}