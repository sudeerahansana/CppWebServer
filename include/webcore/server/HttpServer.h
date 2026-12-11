#pragma once

#include <webcore/server/Server.h>
#include <cstdint>

namespace webcore::server
{
    class HttpServer : public Server
    {
        private:
            char m_buffer[30000] = {0};  //Zero-initialized Buffer to store incoming HTTP requests
            webcore::net::native_handle_t m_newSocket = webcore::net::invalid_handle;  //Socket descriptor for the accepted connection
            
            void accepter() override;  //Override the accepter function to accept incoming HTTP connections
            void handler() override;  //Override the handler function to handle incoming HTTP requests
            void responder() override;  //Override the responder function to send HTTP responses back to clients
        
        public:
            //Constructor for HttpServer Class
            HttpServer(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface, int bklg);
            void launch() override;  //Override the launch function to start the HTTP server
    };
}