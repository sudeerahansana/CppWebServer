#include <webcore/server/HttpServer.h>
#include <iostream>

using namespace std;

int main(){
    // cout << "Starting ..." << endl;
    // cout << "Binding Socket ..." << endl;
    // webcore::net::BindingSocket bindSocket = webcore::net::BindingSocket(AF_INET, SOCK_STREAM, 0, 80, INADDR_ANY);
    // cout << "Listening Socket ..." << endl;
    // webcore::net::ListeningSocket listenSocket = webcore::net::ListeningSocket(AF_INET, SOCK_STREAM, 0, 81, INADDR_ANY,10);

    try
    {
        webcore::server::HttpServer httpServer(AF_INET, SOCK_STREAM, 0, 80, INADDR_ANY, 10);
        std::cout << "HTTP server listening on port 80\n";
        httpServer.launch();
    }
    catch (const std::system_error& e)
    {
        std::cerr << "Fatal: " << e.what() << " (code " << e.code().value() << ")\n";
        return 1;
    }
    return 0;

    // try
    // {
    //     webcore::net::BindingSocket a(AF_INET, SOCK_STREAM, 0, 8081, INADDR_ANY);
    //     webcore::net::BindingSocket b(std::move(a));

    //     std::cout << "a is empty: " << (a.getSocket() == webcore::net::invalid_handle) << "\n";
    //     std::cout << "b is empty: " << (b.getSocket() == webcore::net::invalid_handle) << "\n";
    // }
    // catch (const std::system_error& e)
    // {
    //     std::cerr << e.what() << "\n";
    //     return 1;
    // }
}