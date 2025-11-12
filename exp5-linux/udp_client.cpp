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
    int sock;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER];
    const char *hello_msg = "Hello from UDP client";

    // 1. Create socket file descriptor
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // 2. Setup server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    // Connect to "127.0.0.1" (localhost)
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Send "hello" message to server
    // No "connect" is needed. We just send *to* the server's address.
    sendto(sock, hello_msg, strlen(hello_msg), 0,
           (const struct sockaddr *)&serv_addr, sizeof(serv_addr));
           
    std::cout << "Hello message sent to server." << std::endl;

    socklen_t server_len = sizeof(serv_addr);
    
    // 4. Receive response from server (blocking call)
    int n = recvfrom(sock, (char *)buffer, MAX_BUFFER, MSG_WAITALL,
                     (struct sockaddr *)&serv_addr, &server_len);
    buffer[n] = '\0'; // Null-terminate

    std::cout << "Server replied: " << buffer << std::endl;

    // 5. Close the socket
    close(sock);
    return 0;
}