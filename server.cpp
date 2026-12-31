
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    // STEP 1: Start Windows networking
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    // STEP 2: Create a TCP socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed";
        WSACleanup();
        return 1;
    }

    // STEP 3: Configure server IP and port
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    serverAddress.sin_port = htons(8080);

    // STEP 4: Bind socket to port 8080
    if (bind(serverSocket,
        (sockaddr*)&serverAddress,
        sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // STEP 5: Start listening
    if (listen(serverSocket, 10) == SOCKET_ERROR)
    {
        cout << "Listen failed";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Server running at http://127.0.0.1:8080\n";

    // STEP 6: Wait for browser requests
    while (true)
    {
        SOCKET clientSocket = accept(
            serverSocket, nullptr, nullptr
        );

        if (clientSocket == INVALID_SOCKET)
        {
            cout << "Accept failed\n";
            continue;
        }

        // STEP 7: Receive HTTP request
        char buffer[4096] = {};

        int bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        if (bytesReceived > 0)
        {
            string request(buffer, bytesReceived);

            cout << "\nRequest received:\n";
            cout << request << "\n";

            string body;
            string status;

            // STEP 8: Check HTTP method
            if (request.rfind("GET ", 0) == 0)
            {
                body = "HELLO WORLD";
                status = "HTTP/1.1 200 OK\r\n";
            }
            else
            {
                body = "Method Not Allowed";
                status = "HTTP/1.1 405 Method Not Allowed\r\n";
            }

            // STEP 9: Create HTTP response
            string response = status;

            response += "Content-Type: text/plain; charset=utf-8\r\n";
            response += "Content-Length: " + to_string(body.size()) + "\r\n";
            response += "Connection: close\r\n";
            response += "\r\n";

            response += body;

            // STEP 10: Send response to browser
            size_t totalSent = 0;

            while (totalSent < response.size())
            {
                int sent = send(
                    clientSocket,
                    response.c_str() + totalSent,
                    static_cast<int>(response.size() - totalSent),
                    0
                );

                if (sent <= 0)
                    break;

                totalSent += static_cast<size_t>(sent);
            }
        }

        // STEP 11: Close this client's connection
        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
