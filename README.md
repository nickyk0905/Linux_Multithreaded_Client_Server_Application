# Multithreaded_Linux_Client_Server_Application

A multithreaded TCP client-server application built using **C++17 and Linux socket programming**. The server handles multiple client connections concurrently using worker threads, while mutex-based synchronization protects shared resources and maintains message statistics.

## Features

- **TCP Socket Communication:** Establishes client-server connections using Linux/POSIX sockets.
- **Multiple Client Support:** Accepts multiple clients simultaneously.
- **Multithreading:** Creates a separate worker thread to handle each connected client.
- **Two-Way Communication:** Supports sending messages from clients and receiving responses from the server.
- **Interactive Responses:** Responds to different client messages using predefined response logic.
- **Case-Insensitive Messages:** Processes client messages without case sensitivity.
- **Thread Synchronization:** Uses `std::mutex` and `std::lock_guard` to protect shared resources.
- **Message Tracking:** Maintains the total number of messages received and currently active clients.
- **Graceful Shutdown:** Handles `Ctrl+C` using `SIGINT` and joins worker threads during server shutdown.

## Technologies Used

- C++17
- Linux
- TCP/IP
- POSIX Socket API
- Multithreading (`std::thread`)
- Mutex and Synchronization
- Makefile
- Git

## Project Structure

```text
MultithreadedClientServer/
│
├── src/
│   ├── server.cpp
│   └── client.cpp
│
├── Makefile
└── README.md
```

## How to Build

Clone the repository:

```bash
git clone <your-repository-url>
cd MultithreadedClientServer
```

Compile the project:

```bash
make
```

## How to Run

**1. Start the server**

Open a terminal and run:

```bash
./server
```

Expected output:

```text
Server listening on port 8080...
```

**2. Start the client**

Open another terminal and run:

```bash
./client
```

You can open multiple terminals and run additional clients to test concurrent connections.

**3. Stop the server**

Press `Ctrl+C` in the server terminal to initiate shutdown.

## Example Execution

**Server Output**

```text
Server listening on port 8080...
Client connected
Active clients: 1
Worker thread started
Total messages received: 1
Client says: Hello Server!
Response sent
Client disconnected
Active clients: 0
Worker thread finished
```

**Client Output**

```text
Connected to server!
Message sent: Hello Server!
Server response: Hey there! Nice to hear from you.
```

## Concepts Demonstrated

- TCP client-server architecture
- Socket creation, binding, listening, accepting and connecting
- Concurrent client handling
- Thread creation and management
- Race conditions and data protection
- Mutex-based synchronization
- Shared resource management
- Signal handling and graceful shutdown
- Linux system calls and debugging

## Project Status

**Currently under development.** Further improvements are planned around reliable socket communication, connection handling, error management, and testing.

## Learning Objective

The objective of this project is to gain practical experience with Linux system programming, network communication, multithreading, concurrency, synchronization, and resource management using C++.
