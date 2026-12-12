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

// Returns false if the connection failed before everything was sent.
bool sendAll(webcore::net::native_handle_t sock, const char* data, std::size_t size)
{
    std::size_t sent = 0;
    while (sent < size)
    {
        //On a stream socket, send can accept only part of the data and tell you how much
        const int n = send(sock, data + sent, static_cast<int>(size - sent), 0);
        if (n <= 0)
            return false;
        sent += static_cast<std::size_t>(n);
    }
    return true;
}

void webcore::server::HttpServer::responder()
{
    const std::string body = "Hello, World!";
    const std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: " + std::to_string(body.size()) + "\r\n"
        "\r\n" + body;

    sendAll(m_newSocket, response.data(), response.size());   // if the client is gone, just close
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