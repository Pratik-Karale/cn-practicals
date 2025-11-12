
-----

### 🧠 Core Concepts

  * **TCP Socket (Recap):** We are using TCP, the "phone call" protocol. It's **connection-oriented** (you must connect before talking), **reliable** (it guarantees delivery), and **ordered** (data arrives in the sequence it was sent). This is perfect for both a chat and a file transfer, where you need all the data to arrive correctly.
  * **File I/O (`<fstream>`):** To transfer a file, we must first read it. In C++, we use `std::ifstream` (Input File Stream) to read from a file and `std::ofstream` (Output File Stream) to write to a file. We *must* use **binary mode** (`std::ios::binary`) to ensure the file is copied byte-for-byte, which is essential for images, videos, or executables.
  * **Buffer & Chunking:** You cannot send a large file (e.g., 5MB) in one `send()` command. Network buffers are small. The correct method is to create a small, fixed-size **buffer** (e.g., 1024 bytes). You read a "chunk" of the file into the buffer, send that buffer, then loop to read the next chunk, send it, and so on, until the entire file is sent.
  * **Signaling End-of-File:** How does the client know the file transfer is finished? The simplest way (which we will use) is for the server to `close()` the connection immediately after it finishes sending the last chunk. On the client side, the `recv()` function, which is stuck in a loop, will suddenly return `0`. This `0` return value is the client's signal that the server has hung up and the file is complete.

-----

### 💡 Real-World Example

  * **a. Say Hello:** Any instant messaging or chat application (like WhatsApp or Telegram). When you send a message, it goes over a TCP socket to the server, which then sends it to your friend.
  * **b. File Transfer:** This is the foundation of the web. When you download an image or a PDF from a website, your browser (the client) is doing exactly this: receiving a stream of data in chunks from the web server and writing it to a file on your computer.

-----

### 🖥️ a. Step-by-Step Solution: "Say Hello"

This is a simple client/server exchange. The client sends "Hello" and the server replies "Hello."

#### `hello_server.cpp`

```cpp
#include <iostream>       // For std::cout, std::cerr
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
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    const char *hello_msg = "Hello from server!";

    // 1. Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // 2. Bind socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 3. Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << PORT << "..." << std::endl;

    // 4. Accept the connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    std::cout << "Connection accepted from " << inet_ntoa(address.sin_addr) << std::endl;

    // 5. Read client's message
    read(new_socket, buffer, 1024);
    std::cout << "Client said: " << buffer << std::endl;

    // 6. Send reply
    send(new_socket, hello_msg, strlen(hello_msg), 0);
    std::cout << "Replied: " << hello_msg << std::endl;

    // 7. Close sockets
    close(new_socket);
    close(server_fd);
    return 0;
}
```

#### `hello_client.cpp`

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
    const char *hello_msg = "Hello from client!";
    char buffer[1024] = {0};

    // 1. Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cerr << "Socket creation error" << std::endl;
        return -1;
    }

    // 2. Setup server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // 3. Convert address (localhost)
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address" << std::endl;
        return -1;
    }

    // 4. Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Connection Failed" << std::endl;
        return -1;
    }
    std::cout << "Connected to server..." << std::endl;

    // 5. Send hello message
    send(sock, hello_msg, strlen(hello_msg), 0);
    std::cout << "Sent: " << hello_msg << std::endl;

    // 6. Read server's reply
    read(sock, buffer, 1024);
    std::cout << "Server replied: " << buffer << std::endl;

    // 7. Close socket
    close(sock);
    return 0;
}
```

-----

### 🖥️ b. Step-by-Step Solution: "File Transfer"

This is the more advanced practical. The server reads a file and sends it in chunks. The client receives the chunks and writes them to a new file.

#### `file_server.cpp`

```cpp
#include <iostream>
#include <string>
#include <cstring>
#include <fstream>      // For std::ifstream
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    std::string filename;

    // --- Standard TCP Server Setup (socket, bind, listen) ---
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << PORT << "..." << std::endl;
    
    // --- Wait for connection ---
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Client connected. Ready to send file." << std::endl;
    
    // --- Get filename from server user ---
    std::cout << "Enter filename to send: ";
    std::cin >> filename;

    // --- Open the file in binary mode ---
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        close(new_socket);
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // --- Read file in chunks and send ---
    std::cout << "Sending file: " << filename << "..." << std::endl;
    while (!file.eof()) {
        // Read a chunk of the file
        file.read(buffer, BUFFER_SIZE);
        
        // Get the number of bytes actually read
        std::streamsize bytes_read = file.gcount();
        
        if (bytes_read == 0) {
            break; // End of file
        }

        // Send the chunk over the socket
        if (send(new_socket, buffer, bytes_read, 0) == -1) {
            perror("send failed");
            break;
        }
    }

    // --- Clean up ---
    file.close();
    close(new_socket);  // This close() signals the client we are done
    close(server_fd);
    std::cout << "File sent successfully. Server shutting down." << std::endl;
    
    return 0;
}
```

#### `file_client.cpp`

```cpp
#include <iostream>
#include <string>
#include <cstring>
#include <fstream>      // For std::ofstream
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    std::string filename;

    // --- Standard TCP Client Setup (socket, connect) ---
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cerr << "Socket creation error" << std::endl;
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address" << std::endl;
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Connection Failed" << std::endl;
        return -1;
    }
    
    // --- Get filename from client user ---
    std::cout << "Connected to server. Enter filename to save as: ";
    std::cin >> filename;

    // --- Open the new file for writing in binary mode ---
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not create file: " << filename << std::endl;
        close(sock);
        exit(EXIT_FAILURE);
    }
    
    std::cout << "Receiving file..." << std::endl;
    
    int bytes_received;
    // --- Loop to receive chunks and write to file ---
    while (true) {
        // Receive a chunk from the server
        bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received < 0) {
            perror("recv failed");
            break;
        }

        // If recv() returns 0, it means the server has closed the connection
        if (bytes_received == 0) {
            std::cout << "File transfer complete." << std::endl;
            break; 
        }

        // Write the received chunk to the file
        file.write(buffer, bytes_received);
    }

    // --- Clean up ---
    file.close();
    close(sock);
    
    return 0;
}
```

-----

### 🚀 How to Compile and Run (in Ubuntu)

1.  **Create a test file:** Before you start, create a file for the server to send.

    ```bash
    echo "This is a test file for the TCP transfer practical." > test.txt
    ```

2.  **Compile programs:** Open a terminal and compile all four source files:

    ```bash
    # Compile the "Hello" programs
    g++ hello_server.cpp -o hello_server
    g++ hello_client.cpp -o hello_client

    # Compile the "File Transfer" programs
    g++ file_server.cpp -o file_server
    g++ file_client.cpp -o file_client
    ```

3.  **Run the "Hello" Program:**

      * **Open Terminal 1:** `./hello_server` (It will say "Server listening...")
      * **Open Terminal 2:** `./hello_client` (You will see the "Hello" exchange in both terminals).

4.  **Run the "File Transfer" Program:**

      * **Open Terminal 1:** `./file_server`
          * It will say "Server listening..."
      * **Open Terminal 2:** `./file_client`
          * It will say "Connected..." and ask for a filename. Type: `received.txt` and press Enter.
      * **Switch to Terminal 1:** It will now say "Client connected..." and ask for a filename. Type: `test.txt` and press Enter.
      * You will see the file transfer happen, and both programs will close.

5.  **Verify the transfer:** In your terminal, check that the new file is identical to the original.

    ```bash
    # You can print the contents
    cat received.txt

    # Or, even better, use 'diff' (it should produce no output if files are identical)
    diff test.txt received.txt
    ```