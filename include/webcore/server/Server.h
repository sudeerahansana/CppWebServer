#pragma once

#include <webcore/net/ListeningSocket.h>
#include <cstdint>

namespace webcore::server
{
    class Server
    {
        private:
            webcore::net::ListeningSocket m_listeningSocket;   // by value, not a pointer because now copy is deleted.
            virtual void accepter() =0;  //Function to accept incoming connections
            virtual void handler() =0;  //Function to handle incoming requests 
            virtual void responder() =0;  //Function to send responses back to clients   

        public:
            //Constructor for Server Class
            Server(int domain, int service, int protocol, std::uint16_t port, std::uint32_t networkInterface, int bklg);
            virtual ~Server() = default;

            //Member Functions
            virtual void launch() =0;  //Function to launch the server (to be implemented in derived classes, otherwise it will call functions from the base class)

            //Getters
            webcore::net::ListeningSocket& getListeningSocket();
    };
}