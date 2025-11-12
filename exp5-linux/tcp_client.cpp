#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>    // For inet_pton

#define PORT 8080

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    const char *hello_msg = "Hello from client";
    char buffer[1024] = {0};

    // 1. Create socket file descriptor
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cerr << "\n Socket creation error \n";
        return -1;
    }

    // 2. Setup server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // 3. Convert IPv4 address from text to binary form
    // We connect to "127.0.0.1" (localhost)
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        std::cerr << "\nInvalid address/ Address not supported \n";
        return -1;
    }

    // 4. Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "\nConnection Failed \n";
        return -1;
    }

    std::cout << "Connected to server..." << std::endl;

    // 5. Send data to the server
    send(sock, hello_msg, strlen(hello_msg), 0);
    std::cout << "Hello message sent to server" << std::endl;

    // 6. Read response from the server
    read(sock, buffer, 1024);
    std::cout << "Server replied: " << buffer << std::endl;

    // 7. Close the socket
    close(sock);
    return 0;
}