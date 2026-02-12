# Nexus High-Performance Web Engine

A from-scratch implementation of a multithreaded HTTP server written in C++17 using POSIX sockets. This project demonstrates core concepts of network programming, concurrency, and system design without relying on external web frameworks.

## Features

- **Multithreaded Architecture**: Utilizes a custom thread pool to handle multiple concurrent client connections efficiently.
- **RAII Resource Management**: Ensures proper cleanup of file descriptors and memory using Resource Acquisition Is Initialization principles.
- **Static File Serving**: Capable of serving HTML, CSS, JS, and image files.
- **HTTP/1.1 Support**: Basic support for HTTP methods, headers, and Keep-Alive connections.
- **No External Dependencies**: Built using only the C++ Standard Library and POSIX system calls.

## Project Structure

The project is organized into two main components:

### `server/`
Contains the source code for the backend server logic:
- `main.cpp`: Entry point of the application.
- `server.h/cpp`: Core server class managing socket connections and the accept loop.
- `thread_pool.h/cpp`: Implementation of the worker thread pool for concurrent task execution.
- `http_request.h/cpp` & `http_response.h`: Classes for parsing HTTP requests and formatting responses.
- `socket_wrapper.h`: RAII wrapper for socket file descriptors.

### `frontend/`
Contains the client-side static assets served by the application:
- `index.html`: The main landing page.
- `style.css`: Stylesheets for the frontend.

## Getting Started

### Prerequisites
- GCC/G++ compiler (supporting C++17)
- Make
- POSIX-compliant operating system (Linux, macOS, or WSL on Windows)

### Setting up on Windows (WSL)

Since this project uses POSIX sockets (a standard for Linux/Unix), it cannot run directly on Windows. You must use the Windows Subsystem for Linux (WSL).

1.  **Install WSL**:
    Open PowerShell as Administrator and run:
    ```powershell
    wsl --install
    ```
    Restart your computer if prompted. This will install Ubuntu by default.

2.  **Open Ubuntu**:
    Search for "Ubuntu" in your Start menu and open it. Follow the prompts to create a username and password.

3.  **Install Build Tools**:
    Inside the Ubuntu terminal, run:
    ```bash
    sudo apt update
    sudo apt install build-essential
    ```
    This installs `g++` and `make`.

4.  **Navigate to Project**:
    Your Windows files are mounted under `/mnt/c/`. For example:
    ```bash
    cd "/mnt/c/Users/YourName/Documents/c++ project"
    ```

### Compilation

To compile the project, run the following command in the root directory:

```bash
make
```

This will create a `bin` directory containing the executable.

### Running the Server

Start the server with:

```bash
./bin/http_server
```

The server will start listening on port **8080**. You can access it by navigating to `http://localhost:8080` in your web browser.


```
