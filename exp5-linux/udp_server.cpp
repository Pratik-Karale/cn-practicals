#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

int main() {
    int server_fd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[MAX_BUFFER];
    const char *hello_msg = "Hello from UDP server";

    // 1. Create socket file descriptor
    // AF_INET = IPv4, SOCK_DGRAM = UDP, 0 = IP
    if ((server_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // 2. Setup server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    memset(&client_addr, 0, sizeof(client_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    serv_addr.sin_port = htons(PORT);

    // 3. Bind the socket to the address and port
    if (bind(server_fd, (const struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "UDP Server listening on port " << PORT << "..." << std::endl;

    socklen_t client_len = sizeof(client_addr);

    // 4. Receive message from client (blocking call)
    // recvfrom also "captures" the client's address info
    int n = recvfrom(server_fd, (char *)buffer, MAX_BUFFER, MSG_WAITALL,
                     (struct sockaddr *)&client_addr, &client_len);
    buffer[n] = '\0'; // Null-terminate the string

    std::cout << "Client at " << inet_ntoa(client_addr.sin_addr) 
              << " said: " << buffer << std::endl;

    // 5. Send a response back to that specific client
    sendto(server_fd, hello_msg, strlen(hello_msg), 0,
           (const struct sockaddr *)&client_addr, client_len);

    std::cout << "Hello message sent to client." << std::endl;

    // 6. Close the socket
    close(server_fd);
    return 0;
}