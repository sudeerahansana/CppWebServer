#include <webcore/server/HttpServer.h>
#include <iostream>

using namespace std;

int main(){
    /* cout << "Starting ..." << endl;
    cout << "Binding Socket ..." << endl;
    webcore::net::BindingSocket bindSocket = webcore::net::BindingSocket(AF_INET, SOCK_STREAM, 0, 80, INADDR_ANY);
    cout << "Listening Socket ..." << endl;
    webcore::net::ListeningSocket listenSocket = webcore::net::ListeningSocket(AF_INET, SOCK_STREAM, 0, 81, INADDR_ANY,10); */

    try
    {
        webcore::server::HttpServer httpServer(AF_INET, SOCK_STREAM, 0, 80, INADDR_ANY, 10);
    }
    catch (const std::system_error& e)
    {
        std::cerr << "Fatal: " << e.what() << " (code " << e.code().value() << ")\n";
        return 1;
    }
    return 0;
}