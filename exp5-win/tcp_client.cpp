#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

// Link with ws2_32.lib
#pragma comment (lib, "ws2_32.lib")

#define DEFAULT_PORT "9000"
#define DEFAULT_BUFLEN 512

int main() {
    // 1. Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        std::cerr << "WSAStartup failed: " << iResult << std::endl;
        return 1;
    }

    // 2. Create a socket for the client
    SOCKET ConnectSocket = INVALID_SOCKET;
    addrinfo *result = NULL, *ptr = NULL, hints;

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_protocol = IPPROTO_TCP;

    // Resolve the server address and port (using "localhost" to connect to same machine)
    getaddrinfo("127.0.0.1", DEFAULT_PORT, &hints, &result);
    
    ConnectSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ConnectSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    // 3. Connect to the server
    std::cout << "Connecting to server..." << std::endl;
    iResult = connect(ConnectSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult == SOCKET_ERROR) {
        closesocket(ConnectSocket);
        ConnectSocket = INVALID_SOCKET;
        std::cerr << "Unable to connect to server!" << std::endl;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }
    freeaddrinfo(result);
    std::cout << "Connected!" << std::endl;

    // 4. Send and Receive data
    std::string sendmsg;
    char recvbuf[DEFAULT_BUFLEN];

    std::cout << "Enter message (type 'exit' to quit): ";
    std::getline(std::cin, sendmsg);

    while (sendmsg != "exit") {
        // Send the message
        int iSendResult = send(ConnectSocket, sendmsg.c_str(), (int)sendmsg.length(), 0);
        if (iSendResult == SOCKET_ERROR) {
            std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
            break;
        }

        // Receive the echo
        iResult = recv(ConnectSocket, recvbuf, DEFAULT_BUFLEN, 0);
        if (iResult > 0) {
            recvbuf[iResult] = '\0'; // Null-terminate the received string
            std::cout << "Server echo: " << recvbuf << std::endl;
        } else if (iResult == 0) {
            std::cout << "Connection closed by server." << std::endl;
            break;
        } else {
            std::cerr << "Recv failed: " << WSAGetLastError() << std::endl;
            break;
        }

        std::cout << "Enter message (type 'exit' to quit): ";
        std::getline(std::cin, sendmsg);
    }
    
    // 5. Cleanup
    closesocket(ConnectSocket);
    WSACleanup();
    std::cout << "Client shutting down." << std::endl;
    return 0;
}