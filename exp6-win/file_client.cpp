#include <iostream>
#include <fstream>
#include <vector>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

#define SERVER_IP "127.0.0.1"
#define DEFAULT_PORT "8080"
#define DEFAULT_BUFLEN 4096

int main() {
    const char* filename = "testfile.txt";

    // 1. Check if file exists
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Cannot open file: " << filename << std::endl;
        return 1;
    }

    // 2. Initialize Winsock and connect to server (same as hello_client)
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET ConnectSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(std::stoi(DEFAULT_PORT));
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);
    
    if (connect(ConnectSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Failed to connect." << std::endl;
        closesocket(ConnectSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to server. Sending file: " << filename << std::endl;

    // 3. Send the filename first
    send(ConnectSocket, filename, (int)strlen(filename), 0);
    
    // Use a simple mechanism like sleep to give server time to create file
    // A better way would be to wait for an ACK from the server.
    Sleep(100); 

    // 4. Read file and send its contents
    char buffer[DEFAULT_BUFLEN];
    while (!inFile.eof()) {
        inFile.read(buffer, DEFAULT_BUFLEN);
        if (inFile.gcount() > 0) {
            send(ConnectSocket, buffer, (int)inFile.gcount(), 0);
        }
    }

    std::cout << "File transfer complete." << std::endl;

    // 5. Cleanup
    inFile.close();
    closesocket(ConnectSocket);
    WSACleanup();
    return 0;
}