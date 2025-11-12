#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

// Link with ws2_32.lib
#pragma comment (lib, "ws2_32.lib")

#define DEFAULT_PORT "9001"
#define DEFAULT_BUFLEN 512

int main() {
    // 1. Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        std::cerr << "WSAStartup failed: " << iResult << std::endl;
        return 1;
    }

    // 2. Create socket and resolve server address
    SOCKET ClientSocket = INVALID_SOCKET;
    addrinfo *result = NULL, hints;

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_DGRAM;  // UDP
    hints.ai_protocol = IPPROTO_UDP;

    // Resolve server address (localhost)
    getaddrinfo("127.0.0.1", DEFAULT_PORT, &hints, &result);
    
    ClientSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ClientSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    // 3. Send and Receive (No "connect" step!)
    std::string sendmsg;
    char recvbuf[DEFAULT_BUFLEN];

    std::cout << "Enter message (type 'exit' to quit): ";
    std::getline(std::cin, sendmsg);

    while (sendmsg != "exit") {
        // Send the message to the server
        int iSendResult = sendto(ClientSocket, sendmsg.c_str(), (int)sendmsg.length(), 0, result->ai_addr, (int)result->ai_addrlen);
        if (iSendResult == SOCKET_ERROR) {
            std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
            break;
        }

        // Receive the echo
        iResult = recvfrom(ClientSocket, recvbuf, DEFAULT_BUFLEN, 0, NULL, NULL); // We don't care who it's from
        if (iResult > 0) {
            recvbuf[iResult] = '\0'; // Null-terminate
            std::cout << "Server echo: " << recvbuf << std::endl;
        } else if (iResult == SOCKET_ERROR) {
            std::cerr << "Recv failed: " << WSAGetLastError() << std::endl;
            break;
        }

        std::cout << "Enter message (type 'exit' to quit): ";
        std::getline(std::cin, sendmsg);
    }

    // 4. Cleanup
    freeaddrinfo(result);
    closesocket(ClientSocket);
    WSACleanup();
    std::cout << "Client shutting down." << std::endl;
    return 0;
}