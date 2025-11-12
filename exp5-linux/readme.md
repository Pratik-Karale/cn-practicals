

### 🧠 Core Concepts

  * **Socket:** A socket is an "endpoint" for communication between two programs on a network. You can think of it as a "digital door" or "phone jack" for an application. It is defined by a combination of an **IP address** (which computer) and a **port number** (which application on that computer).
  * **TCP (Transmission Control Protocol):**
      * **Type:** Connection-Oriented.
      * **Analogy:** A phone call. You must first establish a connection (dialing, the other person picks up, you say "hello") before any data is sent.
      * **Key Features:**
          * **Reliable:** Guarantees that all data packets will be delivered.
          * **Ordered:** Guarantees that packets arrive in the same order they were sent.
          * **Error-Checked:** If a packet is lost, it is automatically re-sent.
      * **Process:**
        1.  **Server:** `socket()` -\> `bind()` -\> `listen()` -\> `accept()` (waits for client)
        2.  **Client:** `socket()` -\> `connect()` (dials the server)
        3.  Both use `send()` / `recv()` (or `write()` / `read()`) to talk.
  * **UDP (User Datagram Protocol):**
      * **Type:** Connectionless.
      * **Analogy:** Sending a postcard or a text message. You just add an address and "fire and forget."
      * **Key Features:**
          * **Unreliable:** No guarantee of delivery. Packets can be lost.
          * **Unordered:** Packets may arrive out of order.
          * **Fast & Lightweight:** No connection setup, no re-sending. This low overhead is its main advantage.
      * **Process:**
        1.  **Server:** `socket()` -\> `bind()` (reserves a port to listen on)
        2.  **Client:** `socket()`
        3.  Both use `sendto()` and `recvfrom()`. No `listen()`, `accept()`, or `connect()` is required.

-----

### 💡 Real-World Example

  * **TCP is used for:** Web browsing (HTTP/HTTPS), email (SMTP/IMAP), and file transfers (FTP/SSH). You need **all** the data, and it **must** be in the correct order for a webpage, email, or file to make sense.
  * **UDP is used for:** Online gaming, video streaming, and DNS lookups. In these cases, **speed is more important than 100% reliability**. If you miss one video frame or one game position update, it's better to just skip it and get the *next* one (which is more current) than to pause the entire stream to re-request the lost data.

-----

### 🖥️ a. TCP Client & Server

Here is the complete C++ code for a simple "Hello" message exchange using TCP.

#### `tcp_server.cpp`

```cpp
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
```

#### `tcp_client.cpp`

```cpp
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
```

-----

### 🖥️ b. UDP Client & Server

Notice how much simpler the logic is: no `listen()`, `accept()`, or `connect()`.

#### `udp_server.cpp`

```cpp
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
```

#### `udp_client.cpp`

```cpp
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
```

-----

### 🚀 How to Compile and Run (in Ubuntu)

1.  **Open two terminals** in the same directory.
2.  **Save the code:**
      * Save the first program as `tcp_server.cpp`.
      * Save the second as `tcp_client.cpp`.
      * Save the third as `udp_server.cpp`.
      * Save the fourth as `udp_client.cpp`.
3.  **Compile the programs** using `g++`:
    ```bash
    # Compile the TCP programs
    g++ tcp_server.cpp -o tcp_server
    g++ tcp_client.cpp -o tcp_client

    # Compile the UDP programs
    g++ udp_server.cpp -o udp_server
    g++ udp_client.cpp -o udp_client
    ```
4.  **Run the programs:**
      * **For TCP:** You *must* start the server first.
          * In **Terminal 1**, run: `./tcp_server`
          * In **Terminal 2**, run: `./tcp_client`
      * **For UDP:** The order is less strict, but to see the exchange, run the server first.
          * In **Terminal 1**, run: `./udp_server`
          * In **Terminal 2**, run: `./udp_client`

You will see the "Hello" messages printed in both terminals as they communicate.