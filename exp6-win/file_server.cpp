#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_PORT "8080"
#define DEFAULT_BUFLEN 4096 // Larger buffer for file transfer

int main() {
    // 1. Initialize Winsock and create/bind/listen socket (same as hello_server)
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(std::stoi(DEFAULT_PORT));
    bind(ListenSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr));
    listen(ListenSocket, SOMAXCONN);
    
    std::cout << "Server waiting for a file transfer on port " << DEFAULT_PORT << "..." << std::endl;

    SOCKET ClientSocket = accept(ListenSocket, NULL, NULL);
    closesocket(ListenSocket);

    std::cout << "Client connected, preparing to receive file." << std::endl;

    // 2. First, receive the filename
    char filename[DEFAULT_BUFLEN];
    int iResult = recv(ClientSocket, filename, DEFAULT_BUFLEN, 0);
    filename[iResult] = '\0';

    std::string received_filename = "received_" + std::string(filename);
    std::cout << "Receiving file: " << filename << ". Saving as: " << received_filename << std::endl;

    // 3. Create the file and receive data in a loop
    std::ofstream outFile(received_filename, std::ios::binary);
    char buffer[DEFAULT_BUFLEN];

    while ((iResult = recv(ClientSocket, buffer, DEFAULT_BUFLEN, 0)) > 0) {
        outFile.write(buffer, iResult);
    }

    std::cout << "File transfer complete." << std::endl;

    // 4. Cleanup
    outFile.close();
    closesocket(ClientSocket);
    WSACleanup();
    return 0;
}