
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <csignal>
#include <cerrno>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

int totalMessages = 0;
int activeClients = 0;


/* Handling Race Condition: Use a mutex to protect shared resources (like totalMessages) from concurrent access by multiple threads. This ensures that only one thread can modify the shared resource at a time, preventing data corruption and ensuring thread safety */
mutex messageMutex;


void handleClient(int clientSocket)
{
    {
        lock_guard<mutex> lock(messageMutex);
        activeClients++;

        cout << "Active clients: " << activeClients << '\n';
    }

    cout << "Worker thread started\n";

    while (true)
    {
        char buffer[1024]{};

        ssize_t bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        if (bytesReceived > 0)
        {
            buffer[bytesReceived] = '\0';

            string message(buffer);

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

            cout << "Client says: " << buffer << '\n';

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
            else if (message == "bye" || message == "goodbye")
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


            size_t totalSent = 0;

            while (totalSent < response.size())
            {
                ssize_t bytesSent = send(
                    clientSocket,
                    response.c_str() + totalSent,
                    response.size() - totalSent,
                    0
                );

                if (bytesSent <= 0)
                {
                    perror("Send failed");
                    break;
                }

                totalSent += bytesSent;
            }

            if (totalSent < response.size())
            {
                break;
            }
            cout << "Response sent\n";
        }
        else if (bytesReceived == 0)
        {
            cout << "Client disconnected\n";
            break;
        }
        else
        {
            perror("Receive failed");
            break;
        }
    }

    {
        lock_guard<mutex> lock(messageMutex);
        activeClients--;

        cout << "Active clients: " << activeClients << '\n';
    }

    close(clientSocket);

    cout << "Worker thread finished\n";
}


volatile sig_atomic_t stopServer = 0;

void handleSignal(int signal)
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
        cerr << "Socket creation failed\n";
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
        cerr << "Bind failed\n";
        close(serverSocket);
        return 1;
    }

    // 4. Listen
    if (listen(serverSocket, 5) == -1)
    {
        cerr << "Listen failed\n";
        close(serverSocket);
        return 1;
    }

    cout << "Server listening on port 8080...\n";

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

            perror("Accept failed");
            continue;
        }

        cout << "Client connected\n";

        clientThreads.emplace_back(handleClient, clientSocket);
    }

    cout << "Server shutting down...\n";

    close(serverSocket);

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
