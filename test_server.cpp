#include <iostream>
#include <string>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

int main()
{
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1)
    {
        perror("Socket creation failed");
        return 1;
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == -1)
    {
        perror("Bind failed");
        close(serverSocket);
        return 1;
    }

    if (listen(serverSocket, 5) == -1)
    {
        perror("Listen failed");
        close(serverSocket);
        return 1;
    }

    cout << "Test server listening on port 8080...\n";

    int clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == -1)
    {
        perror("Accept failed");
        close(serverSocket);
        return 1;
    }

    cout << "Actual client connected\n";

    // Receive the first client message
    char buffer[1024];
    string received;

    while (received.find('\n') == string::npos)
    {
        ssize_t bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        received.append(buffer, bytes);
    }

    cout << "Received: " << received;

    // Send TWO responses together in ONE send() call
    string responses =
        "FIRST RESPONSE\n"
        "SECOND RESPONSE\n";

    ssize_t bytesSent = send(
        clientSocket,
        responses.c_str(),
        responses.size(),
        0
    );

    cout << "Sent " << bytesSent << " bytes containing two responses\n";

    // Wait for the actual client to send another message
    received.clear();

    while (received.find('\n') == string::npos)
    {
        ssize_t bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        received.append(buffer, bytes);
    }

    cout << "Received second message: " << received;

    close(clientSocket);
    close(serverSocket);

    cout << "Test server stopped\n";

    return 0;
}
