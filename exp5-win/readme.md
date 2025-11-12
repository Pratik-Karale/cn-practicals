Here is the practical solution for C++ Socket Programming.

This guide provides code for **Windows (using Winsock)**, as it's the most common environment for C++ development in a college setting. The concepts are identical for Linux/macOS, but the header files and library names differ.

-----

**Estimated Time:** 30 minutes (to compile and run both examples)

-----

### 🧠 Core Concepts

  * **Socket:** A software "endpoint" for communication. Think of it as a **door** to your program. Your computer is the building (IP address), and the **port** is the specific door number (e.g., 80 for web).
  * **Server:** The program that **listens** on a specific port. It creates a socket, *binds* it to a port (e.g., "I am now listening at door 9000"), and *waits* for a client to connect.
  * **Client:** The program that **initiates** the connection. It creates its own socket and *connects* to the server's specific IP address and port.
  * **TCP (Transmission Control Protocol):** A **connection-oriented** protocol.
      * **Analogy:** A phone call. You must dial, the other person must pick up (`accept`), and a connection is established *before* you can talk.
      * **Guarantees:** It is **reliable**. It guarantees that all packets will be delivered, they will be in the correct order, and they will be error-checked.
      * **Process:** `connect` -\> `accept` -\> `send/recv` -\> `close`.
  * **UDP (User Datagram Protocol):** A **connectionless** protocol.
      * **Analogy:** A postcard. You just write the address and send it. You don't know if it got there, if it got lost, or if it arrived before another postcard you sent.
      * **Guarantees:** None. It's **unreliable** (by design). Its advantage is being very **fast** and having low overhead.
      * **Process:** Just `sendto` and `recvfrom`. There is no `connect` or `listen`.

-----

### 💡 Real-World Example

  * **TCP:** Used when reliability is non-negotiable.
      * **Web Browsing (HTTP/HTTPS):** You need 100% of the webpage data to load it correctly.
      * **File Transfer (FTP):** A single corrupted bit can make a whole file unusable.
      * **Email (SMTP/IMAP):** You need to receive the *entire* email, not just parts of it.
  * **UDP:** Used when speed is more important than perfect reliability.
      * **Online Gaming:** Sending your character's position 60 times a second. If one packet is lost, it doesn't matter; the next one will arrive 16ms later.
      * **Voice/Video Calls (VoIP):** A tiny, momentary glitch (a lost packet) is better than having the whole call stop and buffer (which TCP would do).
      * **DNS Lookups:** A very fast, simple request ("What's the IP for https://www.google.com/search?q=google.com?").

-----

### 🖥️ Step-by-Step Solution

Here is the complete, commented code. You will need a C++ compiler (like g++ from MinGW or the one in Visual Studio).

> **IMPORTANT:** When compiling, you **must** link the Winsock library.
> If using g++, the command is:
> `g++ your_program.cpp -o your_program.exe -lws2_32`
> The `-lws2_32` is the linker flag for the Winsock library.

#### a. TCP (Connection-Oriented)

We'll make a simple "echo" server. The client sends a message, and the server sends it back.

##### `tcp_server.cpp`

```cpp
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

// Link with ws2_32.lib
#pragma comment (lib, "ws2_32.lib")

#define DEFAULT_PORT "9000"
#define DEFAULT_BUFLEN 512

int main() {
    // 1. Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        std::cerr << "WSAStartup failed: " << iResult << std::endl;
        return 1;
    }

    // 2. Create a socket for the server
    SOCKET ListenSocket = INVALID_SOCKET;
    addrinfo *result = NULL, hints;

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;     // Bind to any IP

    // Resolve the local address and port to be used by the server
    getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);

    ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ListenSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    // 3. Bind the socket
    iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        freeaddrinfo(result);
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }
    freeaddrinfo(result); // No longer needed

    // 4. Listen for a client
    std::cout << "Server listening on port " << DEFAULT_PORT << "..." << std::endl;
    if (listen(ListenSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }

    // 5. Accept a client connection
    SOCKET ClientSocket = INVALID_SOCKET;
    ClientSocket = accept(ListenSocket, NULL, NULL);
    if (ClientSocket == INVALID_SOCKET) {
        std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }
    std::cout << "Client connected!" << std::endl;
    closesocket(ListenSocket); // Close listener, we only accept one client

    // 6. Receive and Send (Echo)
    char recvbuf[DEFAULT_BUFLEN];
    int recvbuflen = DEFAULT_BUFLEN;

    do {
        iResult = recv(ClientSocket, recvbuf, recvbuflen, 0);
        if (iResult > 0) {
            std::cout << "Bytes received: " << iResult << std::endl;
            // Echo the buffer back to the sender
            int iSendResult = send(ClientSocket, recvbuf, iResult, 0);
            if (iSendResult == SOCKET_ERROR) {
                std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
                break;
            }
            std::cout << "Bytes sent (echoed): " << iSendResult << std::endl;
        } else if (iResult == 0) {
            std::cout << "Connection closing..." << std::endl;
        } else {
            std::cerr << "Recv failed: " << WSAGetLastError() << std::endl;
            break;
        }
    } while (iResult > 0);

    // 7. Cleanup
    closesocket(ClientSocket);
    WSACleanup();
    std::cout << "Server shutting down." << std::endl;
    return 0;
}
```

##### `tcp_client.cpp`

```cpp
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

// Link with ws2_32.lib
#pragma comment (lib, "ws2_32.lib")

#define DEFAULT_PORT "9000"
#define DEFAULT_BUFLEN 512

int main() {
    // 1. Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        std::cerr << "WSAStartup failed: " << iResult << std::endl;
        return 1;
    }

    // 2. Create a socket for the client
    SOCKET ConnectSocket = INVALID_SOCKET;
    addrinfo *result = NULL, *ptr = NULL, hints;

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_protocol = IPPROTO_TCP;

    // Resolve the server address and port (using "localhost" to connect to same machine)
    getaddrinfo("127.0.0.1", DEFAULT_PORT, &hints, &result);
    
    ConnectSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ConnectSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    // 3. Connect to the server
    std::cout << "Connecting to server..." << std::endl;
    iResult = connect(ConnectSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult == SOCKET_ERROR) {
        closesocket(ConnectSocket);
        ConnectSocket = INVALID_SOCKET;
        std::cerr << "Unable to connect to server!" << std::endl;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }
    freeaddrinfo(result);
    std::cout << "Connected!" << std::endl;

    // 4. Send and Receive data
    std::string sendmsg;
    char recvbuf[DEFAULT_BUFLEN];

    std::cout << "Enter message (type 'exit' to quit): ";
    std::getline(std::cin, sendmsg);

    while (sendmsg != "exit") {
        // Send the message
        int iSendResult = send(ConnectSocket, sendmsg.c_str(), (int)sendmsg.length(), 0);
        if (iSendResult == SOCKET_ERROR) {
            std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
            break;
        }

        // Receive the echo
        iResult = recv(ConnectSocket, recvbuf, DEFAULT_BUFLEN, 0);
        if (iResult > 0) {
            recvbuf[iResult] = '\0'; // Null-terminate the received string
            std::cout << "Server echo: " << recvbuf << std::endl;
        } else if (iResult == 0) {
            std::cout << "Connection closed by server." << std::endl;
            break;
        } else {
            std::cerr << "Recv failed: " << WSAGetLastError() << std::endl;
            break;
        }

        std::cout << "Enter message (type 'exit' to quit): ";
        std::getline(std::cin, sendmsg);
    }
    
    // 5. Cleanup
    closesocket(ConnectSocket);
    WSACleanup();
    std::cout << "Client shutting down." << std::endl;
    return 0;
}
```

-----

#### b. UDP (Connectionless)

This is also an echo server. Notice how there is no `listen()`, `accept()`, or `connect()`.

##### `udp_server.cpp`

```cpp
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
```

##### `udp_client.cpp`

```cpp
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
```

-----

### How to Run (for both examples):

1.  **Save the Code:** Save the server and client code into separate `.cpp` files (e.g., `tcp_server.cpp` and `tcp_client.cpp`).
2.  **Compile:** Open a command prompt (or Visual Studio Developer Prompt) and compile both files, **remembering to link the `ws2_32` library**.
      * `g++ tcp_server.cpp -o tcp_server.exe -lws2_32`
      * `g++ tcp_client.cpp -o tcp_client.exe -lws2_32`
3.  **Run the Server:** In one command prompt, run the server:
      * `.\tcp_server.exe`
      * It will say "Server listening..."
4.  **Run the Client:** Open a *second* command prompt and run the client:
      * `.\tcp_client.exe`
      * It will connect to the server. You can now type messages in the client window, and you will see the server's echo.
5.  **Repeat:** Follow the same steps for the UDP versions.