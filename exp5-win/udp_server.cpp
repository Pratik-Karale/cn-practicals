#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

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

    // 2. Create a socket
    SOCKET ServerSocket = INVALID_SOCKET;
    addrinfo *result = NULL, hints;

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_DGRAM;  // UDP
    hints.ai_protocol = IPPROTO_UDP;
    hints.ai_flags = AI_PASSIVE;     // Bind to any IP

    getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);

    ServerSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ServerSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    // 3. Bind the socket
    iResult = bind(ServerSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        freeaddrinfo(result);
        closesocket(ServerSocket);
        WSACleanup();
        return 1;
    }
    freeaddrinfo(result);
    std::cout << "UDP server listening on port " << DEFAULT_PORT << "..." << std::endl;

    // 4. Receive and Send (No connection, just wait for data)
    char recvbuf[DEFAULT_BUFLEN];
    sockaddr_in clientAddr; // To store client's address
    int clientAddrSize = sizeof(clientAddr);

    while (true) {
        std::cout << "Waiting for data..." << std::endl;

        // Receive data and get the client's address
        iResult = recvfrom(ServerSocket, recvbuf, DEFAULT_BUFLEN, 0, (SOCKADDR *)&clientAddr, &clientAddrSize);
        if (iResult == SOCKET_ERROR) {
            std::cerr << "recvfrom failed: " << WSAGetLastError() << std::endl;
            continue;
        }

        recvbuf[iResult] = '\0'; // Null-terminate
        std::cout << "Received " << iResult << " bytes from client: " << recvbuf << std::endl;

        // Echo the data back to the *specific client* that sent it
        int iSendResult = sendto(ServerSocket, recvbuf, iResult, 0, (SOCKADDR *)&clientAddr, clientAddrSize);
        if (iSendResult == SOCKET_ERROR) {
            std::cerr << "sendto failed: " << WSAGetLastError() << std::endl;
        } else {
            std::cout << "Echoed " << iSendResult << " bytes back to client." << std::endl;
        }
    }

    // 5. Cleanup (though this server loop is infinite)
    closesocket(ServerSocket);
    WSACleanup();
    return 0;
}