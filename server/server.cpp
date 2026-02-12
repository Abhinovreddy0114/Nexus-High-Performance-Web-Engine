#include "server.h"
#include "socket_wrapper.h"
#include "http_request.h"
#include "http_response.h"
#include "utils.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <filesystem>

Server::Server(int port, int numThreads) 
    : port_(port), serverFd_(-1), threadPool_(numThreads), checkStop_(false) {}

Server::~Server() {
    stop();
}

void Server::start() {
    serverFd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd_ < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return;
    }

    int opt = 1;
    if (setsockopt(serverFd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "setsockopt failed" << std::endl;
        close(serverFd_);
        return;
    }

    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    if (bind(serverFd_, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Bind failed" << std::endl;
        close(serverFd_);
        return;
    }

    if (listen(serverFd_, 1000) < 0) { // Backlog of 1000
        std::cerr << "Listen failed" << std::endl;
        close(serverFd_);
        return;
    }

    std::cout << "Server started on port " << port_ << std::endl;
    acceptLoop();
}

void Server::stop() {
    checkStop_ = true;
    if (serverFd_ != -1) {
        close(serverFd_);
        serverFd_ = -1;
    }
}

void Server::acceptLoop() {
    while (!checkStop_) {
        sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        int clientFd = accept(serverFd_, (struct sockaddr*)&clientAddr, &clientLen);

        if (clientFd < 0) {
            if (checkStop_) break;
            std::cerr << "Accept failed" << std::endl;
            continue;
        }

        // Push to thread pool
        try {
            threadPool_.enqueue([this, clientFd] {
                this->handleClient(clientFd);
            });
        } catch (...) {
            std::cerr << "Failed to enqueue task" << std::endl;
            close(clientFd);
        }
    }
}

void Server::handleClient(int clientFd) {
    SocketWrapper socket(clientFd); // RAII wrapper

    // Set a timeout for recv to prevent a single client from holding a thread indefinitely
    struct timeval timeout;
    timeout.tv_sec = 5; // 5 seconds timeout
    timeout.tv_usec = 0;
    setsockopt(clientFd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    
    char buffer[4096];
    bool keepAlive = true;

    while (keepAlive) {
        ssize_t bytesRead = recv(socket.get(), buffer, sizeof(buffer) - 1, 0);
        
        if (bytesRead <= 0) {
            // 0 = closed by client, -1 = error or timeout
            break;
        }
        
        buffer[bytesRead] = '\0';
        std::string rawRequest(buffer);
        
        HttpRequest request(rawRequest);
        
        // Check for Keep-Alive header
        std::string connectionHeader = request.getHeader("Connection");
        if (connectionHeader == "close") {
            keepAlive = false;
        } else {
            // Default to keep-alive for HTTP/1.1
            keepAlive = true;
        }

        std::string path = request.getPath();
        if (path == "/") {
            path = "/index.html";
        }
        
        // Security check: prevent directory traversal
        if (path.find("..") != std::string::npos) {
             HttpResponse response(HttpResponse::Status::NOT_FOUND);
             std::string respStr = response.toString();
             send(socket.get(), respStr.c_str(), respStr.size(), 0);
             break;
        }

        // Determine file path
        std::string publicDir = "frontend"; 
        std::string filePath = publicDir + path;
        
        std::string content = readFile(filePath);
        
        HttpResponse response;
        if (content.empty()) {
            response.setStatus(HttpResponse::Status::NOT_FOUND);
            response.setBody("404 Not Found");
            response.setContentType("text/plain");
        } else {
            response.setStatus(HttpResponse::Status::OK);
            response.setBody(content);
            response.setContentType(getMimeType(filePath));
        }

        if (keepAlive) {
             response.setHeader("Connection", "keep-alive");
        } else {
             response.setHeader("Connection", "close");
        }
        
        std::string responseStr = response.toString();
        send(socket.get(), responseStr.c_str(), responseStr.size(), 0);
    }
}
