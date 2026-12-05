# Multithreaded Linux Client-Server Application

A multithreaded TCP client-server application developed in C++ on Linux using POSIX sockets and the C++ Standard Thread Library. The server handles multiple client connections concurrently using dedicated worker threads, processes incoming messages, sends appropriate responses, and maintains shared server statistics with thread synchronization.

## 🚀 Features

- **TCP Socket Communication:** Establishes reliable client-server communication using TCP sockets.
- **Concurrent Client Handling:** Supports multiple clients connecting to the server simultaneously.
- **Multithreading:** Creates a dedicated worker thread to handle each connected client.
- **Message Processing:** Receives client messages and generates responses based on predefined commands.
- **Thread Synchronization:** Uses `std::mutex` and `std::lock_guard` to protect shared resources from race conditions.
- **Server Statistics:** Maintains and displays the total number of messages received and currently active clients.
- **Connection Management:** Handles client connections, normal disconnections, and worker thread completion.
- **Graceful Shutdown:** Handles server termination and performs shutdown cleanup.

## 🛠️ Technologies Used

- **Language:** C++
- **Operating System:** Linux (Ubuntu / WSL)
- **Networking:** TCP/IP, POSIX Sockets
- **Concurrency:** C++ Multithreading (`std::thread`)
- **Synchronization:** `std::mutex`, `std::lock_guard`
- **System APIs:** Linux socket APIs
- **Build Tools:** g++, Make

## 📂 Project Structure

```text
MultithreadedClientServer/
│
├── src/
│   ├── server.cpp
│   └── client.cpp
│
├── Makefile
│
└── README.md
```

## ⚙️ Prerequisites

Ensure the following tools are installed:

- Linux / Ubuntu / WSL
- GCC / G++ compiler
- GNU Make

Install the required tools:

```bash
sudo apt update
sudo apt install build-essential
```

## 🔨 Build Instructions

Clone the repository:

```bash
git clone https://github.com/nickyk0905/Linux_Multithreaded_Client_Server_Application.git
```

Navigate to the project directory:

```bash
cd Linux_Multithreaded_Client_Server_Application
```

Compile the application:

```bash
make
```

## ▶️ Running the Application

### 1. Start the Server

Open a terminal and execute:

```bash
./server
```

The server starts listening for incoming client connections on port **8080**.

### 2. Start the Client

Open another terminal and execute:

```bash
./client
```

Multiple client instances can be started in separate terminals to test concurrent connections.

### 3. Exchange Messages

Once connected, enter messages in the client terminal.

The server processes incoming messages and sends responses based on predefined commands.

Type:

```text
exit
```

to disconnect a client.

## 🔄 Example Commands

The server supports predefined message handling, including:

| Client Message | Server Response |
|---|---|
| hi / hello | Greeting response |
| how are you | Status response |
| what are you doing | Activity response |
| who are you | Server identification response |
| Other messages | Default response |

## 🧵 Multithreading and Synchronization

The server uses a separate worker thread for each connected client.

Shared server statistics are protected using mutex-based synchronization:

- `std::thread` – Creates worker threads for client connections.
- `std::mutex` – Protects shared variables.
- `std::lock_guard` – Provides automatic mutex locking and unlocking using RAII.

This helps prevent race conditions when multiple clients communicate with the server simultaneously.

## 📊 Server Monitoring

The server tracks and displays:

- Number of active client connections.
- Total messages received.
- Client connection and disconnection events.
- Worker thread creation and completion.
- Server shutdown messages.

## 🎯 Learning Outcomes

Through this project, I gained practical experience with:

- TCP/IP networking and socket programming.
- Client-server architecture.
- Multithreaded application development in C++.
- Concurrent client connection handling.
- Thread synchronization and shared resource management.
- Race condition prevention.
- Linux system programming and debugging.

## 🔮 Future Improvements

- Dynamic thread pool implementation.
- Improved message protocol and command handling.
- Client authentication.
- Non-blocking I/O using `poll()` or `epoll()`.
- More robust error handling and connection recovery.

## 👨‍💻 Author

**Nicky Kumari**

- GitHub: https://github.com/nickyk0905

---

*Developed as a hands-on C++ Linux system programming project to explore socket programming, multithreading, concurrency, and synchronization.*
