#include "Networking/Networking.h"
#include <iostream>

using namespace std;

int main(){
    /* cout << "Starting ..." << endl;
    cout << "Binding Socket ..." << endl;
    Networking::BindingSocket bindSocket = Networking::BindingSocket(AF_INET, SOCK_STREAM, 0, 80, INADDR_ANY);
    cout << "Listening Socket ..." << endl;
    Networking::ListeningSocket listenSocket = Networking::ListeningSocket(AF_INET, SOCK_STREAM, 0, 81, INADDR_ANY,10); */

    Networking::HttpServer httpServer(AF_INET, SOCK_STREAM, 0, 80, INADDR_ANY, 10);
    return 0;
}