
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <csignal>
#include <cerrno>
#include <cctype>
#include <algorithm>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

constexpr size_t MAX_MESSAGE_SIZE = 4096;

int totalMessages = 0;
int activeClients = 0;

mutex messageMutex;

vector<int> activeClientSockets;


void handleClient(int clientSocket)
{
    {
        lock_guard<mutex> lock(messageMutex);
        activeClients++;

        cout << "Active clients: " << activeClients << '\n';
    }

    cout << "Worker thread started\n";

    string receiveBuffer;

    while (true)
    {
        char buffer[1024];
        bool disconnected = false;

        size_t newlinePos = receiveBuffer.find('\n');

        // Receive data until a complete message is available
        while (newlinePos == string::npos)
        {
            if (receiveBuffer.size() > MAX_MESSAGE_SIZE)
            {
                cout << "Client sent an oversized message. "
                     << "Disconnecting client.\n";

                disconnected = true;
                break;
            }

            ssize_t bytesReceived = recv(
                clientSocket,
                buffer,
                sizeof(buffer),
                0
            );

            if (bytesReceived > 0)
            {
                receiveBuffer.append(buffer, bytesReceived);
                newlinePos = receiveBuffer.find('\n');
            }
            else if (bytesReceived == 0)
            {
                cout << "Client disconnected normally\n";
                disconnected = true;
                break;
            }
            else
            {
                if (errno == EINTR)
                {
                    continue;
                }

                if (errno == ECONNRESET)
                {
                    cout << "Client connection reset unexpectedly\n";
                }
                else
                {
                    perror("Receive failed");
                }

                disconnected = true;
                break;
            }
        }

        if (disconnected)
        {
            break;
        }

        // Reject an oversized complete message
        if (newlinePos > MAX_MESSAGE_SIZE)
        {
            cout << "Client sent an oversized message. "
                 << "Disconnecting client.\n";

            break;
        }

        // Extract one complete message
        string message = receiveBuffer.substr(0, newlinePos);

        receiveBuffer.erase(0, newlinePos + 1);

        {
            lock_guard<mutex> lock(messageMutex);

            totalMessages++;

            cout << "Total messages received: "
                 << totalMessages << '\n';
        }

        for (char &ch : message)
        {
            ch = tolower(static_cast<unsigned char>(ch));
        }

        cout << "Client says: " << message << '\n';

        string response;

        if (message == "hi!" || message == "hello" || message == "hey")
        {
            response = "Hey there! Nice to hear from you.";
        }
        else if (message == "how are you?")
        {
            response = "I am doing great! Thanks for asking. How about you?";
        }
        else if (message == "i am good" || message == "i am fine")
        {
            response = "Glad to hear that! What are you up to today?";
        }
        else if (message == "what are you doing?")
        {
            response = "I am handling your request on the server!";
        }
        else if (message == "who are you?")
        {
            response = "I am your multithreaded C++ server.";
        }
        else if (message == "what is your name?")
        {
            response = "You can call me ServerBot!";
        }
        else if (message == "nice to meet you")
        {
            response = "Likewise! Happy to connect with you.";
        }
        else if (message == "thank you" || message == "thanks")
        {
            response = "You're most welcome!";
        }
        else if (message == "good morning")
        {
            response = "Good morning! Hope you have a wonderful day.";
        }
        else if (message == "good night")
        {
            response = "Good night! Take care.";
        }
        else if (message == "where are you?")
        {
            response = "I am running on your Linux server.";
        }
        else if (message == "are you busy?")
        {
            response = "Never too busy for a client request!";
        }
        else if (message == "tell me a joke")
        {
            response = "Why do programmers prefer dark mode? Because light attracts bugs!";
        }
        else if (message == "do you like programming?")
        {
            response = "Absolutely! Especially C++ and multithreading.";
        }
        else if (message == "bye" || message == "goodbye" || message == "good bye")
        {
            response = "Goodbye! It was nice talking to you.";
        }
        else if (message == "help")
        {
            response = "Try saying hello, asking how I am, or requesting a joke!";
        }
        else
        {
            response = "I am not sure how to respond to that. Tell me something else!";
        }

        response += '\n';

        // Send the complete response
        size_t totalSent = 0;

        while (totalSent < response.size())
        {
            ssize_t bytesSent = send(
                clientSocket,
                response.c_str() + totalSent,
                response.size() - totalSent,
                MSG_NOSIGNAL
            );

            if (bytesSent < 0)
            {
                if (errno == EINTR)
                {
                    continue;
                }

                if (errno == EPIPE || errno == ECONNRESET ||
                    errno == ENOTCONN)
                {
                    cout << "Client disconnected while sending response\n";
                }
                else
                {
                    perror("Send failed");
                }

                disconnected = true;
                break;
            }

            if (bytesSent == 0)
            {
                cout << "Send returned zero. Closing client connection\n";
                disconnected = true;
                break;
            }

            totalSent += bytesSent;
        }

        if (disconnected)
        {
            break;
        }

        cout << "Response sent\n";
    }

    {
        lock_guard<mutex> lock(messageMutex);

        activeClients--;

        // Remove this socket from the connected-client list
        activeClientSockets.erase(
            remove(
                activeClientSockets.begin(),
                activeClientSockets.end(),
                clientSocket
            ),
            activeClientSockets.end()
        );

        cout << "Active clients: " << activeClients << '\n';
    }

    close(clientSocket);

    cout << "Worker thread finished\n";
}


volatile sig_atomic_t stopServer = 0;

void handleSignal(int)
{
    stopServer = 1;
}


int main()
{
    vector<thread> clientThreads;

    // 1. Create server socket
    int serverSocket = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    if (serverSocket == -1)
    {
        perror("Socket creation failed");
        return 1;
    }

    // 2. Configure server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind
    if (bind(
            serverSocket,
            (sockaddr*)&serverAddress,
            sizeof(serverAddress)) == -1)
    {
        perror("Bind failed");
        close(serverSocket);
        return 1;
    }

    // 4. Listen
    if (listen(serverSocket, 5) == -1)
    {
        perror("Listen failed");
        close(serverSocket);
        return 1;
    }

    cout << "Server listening on port 8080...\n";
    cout << "Maximum message size: "
         << MAX_MESSAGE_SIZE << " bytes.\n";

    // Register SIGINT handler for Ctrl+C
    struct sigaction action{};

    action.sa_handler = handleSignal;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    sigaction(SIGINT, &action, nullptr);

    // 5. Continuously accept clients
    while (!stopServer)
    {
        int clientSocket = accept(
            serverSocket,
            nullptr,
            nullptr
        );

        if (clientSocket == -1)
        {
            if (errno == EINTR && stopServer)
            {
                break;
            }

            if (errno == EINTR)
            {
                continue;
            }

            perror("Accept failed");
            continue;
        }

        cout << "Client connected\n";

        {
            lock_guard<mutex> lock(messageMutex);
            activeClientSockets.push_back(clientSocket);
        }

        clientThreads.emplace_back(handleClient, clientSocket);
    }

    cout << "\nServer shutting down...\n";

    // 6. Close the communication on all connected client sockets
    {
        lock_guard<mutex> lock(messageMutex);

        cout << "Closing active client connections...\n";

        for (int clientSocket : activeClientSockets)
        {
            shutdown(clientSocket, SHUT_RDWR);
        }
    }

    // 7. Close the listening socket
    close(serverSocket);

    // 8. Wait for all worker threads to finish
    for (thread &clientThread : clientThreads)
    {
        if (clientThread.joinable())
        {
            clientThread.join();
        }
    }

    cout << "All worker threads finished.\n";

    return 0;
}