#ifndef SERVER_H
#define SERVER_H

#include "thread_pool.h"
#include <string>
#include <atomic>

class Server {
public:
    Server(int port = 8080, int numThreads = std::thread::hardware_concurrency());
    ~Server();

    void start();
    void stop();

private:
    int port_;
    int serverFd_;
    ThreadPool threadPool_;
    std::atomic<bool> checkStop_;

    void acceptLoop();
    void handleClient(int clientFd);
};

#endif // SERVER_H
