#ifndef SOCKET_WRAPPER_H
#define SOCKET_WRAPPER_H

#include <unistd.h>
#include <iostream>

class SocketWrapper {
public:
    explicit SocketWrapper(int fd) : fd_(fd) {}

    ~SocketWrapper() {
        if (fd_ != -1) {
            close(fd_);
        }
    }

    // Disable copy
    SocketWrapper(const SocketWrapper&) = delete;
    SocketWrapper& operator=(const SocketWrapper&) = delete;

    // Enable move
    SocketWrapper(SocketWrapper&& other) noexcept : fd_(other.fd_) {
        other.fd_ = -1;
    }

    SocketWrapper& operator=(SocketWrapper&& other) noexcept {
        if (this != &other) {
            if (fd_ != -1) {
                close(fd_);
            }
            fd_ = other.fd_;
            other.fd_ = -1;
        }
        return *this;
    }

    int get() const { return fd_; }
    
    // Release ownership of the fd
    int release() {
        int temp = fd_;
        fd_ = -1;
        return temp;
    }

    // Implicit conversion to int for convenience
    operator int() const { return fd_; }

private:
    int fd_ = -1;
};

#endif // SOCKET_WRAPPER_H
