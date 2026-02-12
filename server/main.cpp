#include "server.h"
#include <iostream>
#include <csignal>

Server* serverPtr = nullptr;

void signalHandler(int signum) {
    std::cout << "\nInterrupt signal (" << signum << ") received.\n";
    if (serverPtr) {
        serverPtr->stop();
    }
    exit(signum);
}

int main() {
    // Register signal handler for graceful shutdown
    signal(SIGINT, signalHandler);

    Server server(8080);
    serverPtr = &server;

    std::cout << "Starting server..." << std::endl;
    server.start();

    return 0;
}
