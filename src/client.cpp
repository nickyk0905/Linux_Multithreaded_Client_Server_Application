#include <iostream>
#include <string>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

int main()
{
    // 1. Create socket
    int clientSocket = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    if (clientSocket == -1)
    {
        cerr << "Socket creation failed\n";
        return 1;
    }

    // 2. Configure server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    if (inet_pton(
            AF_INET,
            "127.0.0.1",
            &serverAddress.sin_addr) <= 0)
    {
        cerr << "Invalid server address\n";
        close(clientSocket);
        return 1;
    }

    // 3. Connect to server
    if (connect(
            clientSocket,
            (sockaddr*)&serverAddress,
            sizeof(serverAddress)) == -1)
    {
        cerr << "Connection failed\n";
        close(clientSocket);
        return 1;
    }

    cout << "Connected to server!\n";
    cout << "Type messages. Type 'exit' to disconnect.\n";

    while (true)
    {
        string message;

        cout << "\nYou: ";
        getline(cin, message);

        if (message == "exit")
        {
            break;
        }

        if (message.empty())
        {
            continue;
        }

        // Send message
        ssize_t bytesSent = send(
            clientSocket,
            message.c_str(),
            message.size(),
            0
        );

        if (bytesSent == -1)
        {
            cerr << "Send failed\n";
            break;
        }

        // Receive response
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

            cout << "Server: "
                 << buffer << '\n';
        }
        else if (bytesReceived == 0)
        {
            cout << "Server disconnected.\n";
            break;
        }
        else
        {
            cerr << "Receive failed\n";
            break;
        }
    }

    close(clientSocket);

    cout << "Disconnected from server.\n";

    return 0;
}