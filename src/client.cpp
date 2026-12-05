
#include <iostream>
#include <string>
#include <cerrno>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

constexpr size_t MAX_MESSAGE_SIZE = 4096;

int main()
{
    // 1. Create client socket
    int clientSocket = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    if (clientSocket == -1)
    {
        perror("Socket creation failed");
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
        perror("Connection failed");
        close(clientSocket);
        return 1;
    }

    cout << "Connected to server!\n";
    cout << "Type messages. Type 'exit' to disconnect.\n";
    cout << "Maximum message size: " << MAX_MESSAGE_SIZE << " bytes.\n\n";

    // Persistent buffer for incoming server responses
    string receiveBuffer;

    while (true)
    {
        string message;

        cout << "You: ";

        if (!getline(cin, message))
        {
            cout << "\nInput closed. Disconnecting...\n";
            break;
        }

        if (message == "exit")
        {
            break;
        }

        if (message.empty())
        {
            continue;
        }

        // Validate outgoing message size
        if (message.size() > MAX_MESSAGE_SIZE)
        {
            cout << "Message too large! Maximum allowed size is "
                 << MAX_MESSAGE_SIZE << " bytes.\n\n";
            continue;
        }

        message += '\n';

        // Send the complete message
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
                {
                    continue;
                }

                if (errno == EPIPE || errno == ECONNRESET ||
                    errno == ENOTCONN)
                {
                    cout << "Server disconnected while sending.\n";
                }
                else
                {
                    perror("Send failed");
                }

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

        // Receive the complete server response
        char buffer[1024];

        size_t newlinePos = receiveBuffer.find('\n');

        while (newlinePos == string::npos)
        {
            // Check whether an incomplete response is oversized
            if (receiveBuffer.size() > MAX_MESSAGE_SIZE)
            {
                cout << "Server response exceeded the maximum "
                     << "message size. Disconnecting.\n";

                close(clientSocket);
                return 1;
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
                cout << "Server disconnected normally.\n";
                close(clientSocket);
                return 0;
            }
            else
            {
                if (errno == EINTR)
                {
                    continue;
                }

                if (errno == ECONNRESET)
                {
                    cout << "Server connection reset unexpectedly.\n";
                }
                else
                {
                    perror("Receive failed");
                }

                close(clientSocket);
                return 1;
            }
        }

        // Validate the complete response
        if (newlinePos > MAX_MESSAGE_SIZE)
        {
            cout << "Server response exceeded the maximum "
                 << "message size. Disconnecting.\n";

            close(clientSocket);
            return 1;
        }

        // Extract one complete response
        string response = receiveBuffer.substr(0, newlinePos);

        // Preserve remaining received data
        receiveBuffer.erase(0, newlinePos + 1);

        cout << "Server: " << response << '\n';
        cout << '\n';
    }

    // 4. Close client socket
    close(clientSocket);

    cout << "Disconnected from server.\n";

    return 0;
}