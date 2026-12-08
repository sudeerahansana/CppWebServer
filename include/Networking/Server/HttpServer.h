#pragma once

#include "Server.h"
#include <iostream>

namespace Networking
{
    class HttpServer : public Server
    {
        private:
            char m_buffer[30000] = {0};  //Zero-initialized Buffer to store incoming HTTP requests
            int m_newSocket;  //Socket descriptor for the accepted connection
            
            void accepter() override;  //Override the accepter function to accept incoming HTTP connections
            void handler() override;  //Override the handler function to handle incoming HTTP requests
            void responder() override;  //Override the responder function to send HTTP responses back to clients
        
        public:
            //Constructor for HttpServer Class
            HttpServer(int domain, int service, int protocol, int port, u_long networkInterface, int bklg);
            void launch() override;  //Override the launch function to start the HTTP server
    };
}