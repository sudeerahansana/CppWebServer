#pragma once

#include <iostream>
#include "../Sockets/ListeningSocket.h"

namespace Networking
{
    class Server
    {
        private:
            ListeningSocket* m_listeningSocket;  //Pointer to the ListeningSocket object for the server
            virtual void accepter() =0;  //Function to accept incoming connections
            virtual void handler() =0;  //Function to handle incoming requests 
            virtual void responder() =0;  //Function to send responses back to clients   
        
        public:
            //Constructor for Server Class
            Server(int domain, int service, int protocol, int port, u_long networkInterface, int bklg);
            virtual void launch() =0;  //Function to launch the server (to be implemented in derived classes, otherwise it will call functions from the base class)
            ListeningSocket* getListeningSocket();  //Getter for the ListeningSocket object
    };
}