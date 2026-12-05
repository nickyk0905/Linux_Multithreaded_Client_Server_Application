
#include <iostream>
#include <string>
#include <cerrno>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

int main()
{
    // 1. Create client socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1)
    {
        perror("Socket creation failed");
        return 1;
    }

    // 2. Configure server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    if (inet_pton(AF_INET, "127.0.0.1",
                  &serverAddress.sin_addr) <= 0)
    {
        cerr << "Invalid server address\n";
        close(clientSocket);
        return 1;
    }

    // 3. Connect to server
    if (connect(clientSocket,
                (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == -1)
    {
        perror("Connection failed");
        close(clientSocket);
        return 1;
    }

    cout << "Connected to server!\n";

    // 4. Create an oversized message
    string message(4097, 'A');
    message += '\n';

    cout << "Sending message of 4097 bytes...\n";

    // 5. Send the complete message
    size_t totalSent = 0;

    while (totalSent < message.size())
    {
        ssize_t bytesSent = send(
            clientSocket,
            message.c_str() + totalSent,
            message.size() - totalSent,
            MSG_NOSIGNAL
        );

        if (bytesSent < 0)
        {
            if (errno == EINTR)
                continue;

            perror("Send failed");
            close(clientSocket);
            return 1;
        }

        if (bytesSent == 0)
        {
            cout << "Connection closed while sending.\n";
            close(clientSocket);
            return 1;
        }

        totalSent += bytesSent;
    }

    cout << "Oversized message sent successfully.\n";

    // 6. Close client socket
    close(clientSocket);

    cout << "Test client disconnected.\n";

    return 0;
}