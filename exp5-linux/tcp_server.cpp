#include <iostream>       // For standard I/O (cout, cerr)
#include <string>         // For std::string
#include <cstring>        // For memset
#include <unistd.h>       // For close(), read(), write()
#include <sys/socket.h>   // For socket(), bind(), listen(), accept()
#include <netinet/in.h>   // For sockaddr_in, INADDR_ANY, htons
#include <arpa/inet.h>    // For inet_ntoa

#define PORT 8080

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    const char *hello_msg = "Hello from server";

    // 1. Create socket file descriptor
    // AF_INET = IPv4, SOCK_STREAM = TCP, 0 = IP
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // 2. Setup socket address structure
    address.sin_family = AF_INET;         // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Listen on all available interfaces (0.0.0.0)
    address.sin_port = htons(PORT);       // Convert port to network byte order

    // 3. Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 4. Listen for incoming connections (backlog of 3)
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << PORT << "..." << std::endl;

    // 5. Accept an incoming connection
    // This is a blocking call - it waits until a client connects
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Connection accepted from " << inet_ntoa(address.sin_addr) << std::endl;

    // 6. Read data from the client
    read(new_socket, buffer, 1024);
    std::cout << "Client said: " << buffer << std::endl;

    // 7. Send a response to the client
    send(new_socket, hello_msg, strlen(hello_msg), 0);
    std::cout << "Hello message sent to client" << std::endl;

    // 8. Close the sockets
    close(new_socket);
    close(server_fd);
    return 0;
}