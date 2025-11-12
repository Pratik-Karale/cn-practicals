
-----

**Estimated Time:** 30-40 minutes (including coding and compiling)

-----

### 🧠 Core Concepts

  * **Windows Sockets API (Winsock):** This is the specific library Windows provides for network programming. It's the Windows equivalent of the POSIX sockets library used on Linux/macOS.
  * **WSAStartup():** Before you can make any socket calls on Windows, you **must** initialize the Winsock library. This function loads the necessary `ws2_32.dll` file into your program's memory. It's the very first networking step.
  * **WSACleanup():** When your program is finished with its network operations, this function must be called to release the resources allocated by `WSAStartup()`. It's the very last networking step.
  * **Linking `ws2_32.lib`:** Winsock functions are not part of the standard C++ library. You must explicitly tell the compiler to link against the Winsock library file (`ws2_32.lib`). Forgetting this step is the most common cause of compilation errors.
  * **`SOCKET` data type:** On Windows, the socket descriptor is of type `SOCKET` (unsigned integer), unlike the standard `int` used on Linux.
  * **`closesocket()`:** The function to close a socket on Windows is `closesocket()`, not the POSIX `close()`.

-----

### 💡 Real-World Example

The process is identical to a phone call.

1.  The **Server** gets a phone line (`socket`), gets a phone number (`bind`), and turns the ringer on (`listen`). It then waits for a call (`accept`).
2.  The **Client** gets a phone (`socket`) and dials the server's specific number (`connect`).
3.  The server's phone rings, and it picks up (`accept` completes). A connection is now established.
4.  They can talk back and forth (`send`/`recv`). This could be a simple "Hello" or a complex file transfer where the client reads and sends the file piece by piece.
5.  When done, they both hang up (`closesocket`).

-----

### 🖥️ a. Say Hello to Each Other

This program establishes a connection, the client sends a message, and the server replies.

#### `hello_server.cpp`

```cpp
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

// Link with Ws2_32.lib
#pragma comment (lib, "Ws2_32.lib")

#define DEFAULT_PORT "8080"
#define DEFAULT_BUFLEN 512

int main() {
    // 1. Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        std::cerr << "WSAStartup failed: " << iResult << std::endl;
        return 1;
    }

    // 2. Create a socket for the server to listen for client connections
    SOCKET ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ListenSocket == INVALID_SOCKET) {
        std::cerr << "socket failed with error: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // 3. Bind the socket to our IP address and port
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Listen on any available network interface
    serverAddr.sin_port = htons(std::stoi(DEFAULT_PORT));

    iResult = bind(ListenSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr));
    if (iResult == SOCKET_ERROR) {
        std::cerr << "bind failed with error: " << WSAGetLastError() << std::endl;
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }

    // 4. Listen for incoming connections
    if (listen(ListenSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen failed with error: " << WSAGetLastError() << std::endl;
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Server is listening on port " << DEFAULT_PORT << "..." << std::endl;

    // 5. Accept a client socket
    SOCKET ClientSocket = accept(ListenSocket, NULL, NULL);
    if (ClientSocket == INVALID_SOCKET) {
        std::cerr << "accept failed with error: " << WSAGetLastError() << std::endl;
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Client connected!" << std::endl;
    closesocket(ListenSocket); // No longer need the listening socket

    // 6. Receive and send data
    char recvbuf[DEFAULT_BUFLEN];
    int recvbuflen = DEFAULT_BUFLEN;
    
    // Receive data from client
    iResult = recv(ClientSocket, recvbuf, recvbuflen, 0);
    if (iResult > 0) {
        recvbuf[iResult] = '\0'; // Null-terminate the received string
        std::cout << "Client said: " << recvbuf << std::endl;

        // Send a response back to the client
        const char* sendbuf = "Hello from the server!";
        iResult = send(ClientSocket, sendbuf, (int)strlen(sendbuf), 0);
        if (iResult == SOCKET_ERROR) {
            std::cerr << "send failed: " << WSAGetLastError() << std::endl;
        }
    } else {
        std::cerr << "recv failed: " << WSAGetLastError() << std::endl;
    }

    // 7. Cleanup
    closesocket(ClientSocket);
    WSACleanup();
    return 0;
}
```

#### `hello_client.cpp`

```cpp
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

#pragma comment (lib, "Ws2_32.lib")

#define SERVER_IP "127.0.0.1"
#define DEFAULT_PORT "8080"
#define DEFAULT_BUFLEN 512

int main() {
    // 1. Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        std::cerr << "WSAStartup failed: " << iResult << std::endl;
        return 1;
    }

    // 2. Create a socket for connecting to the server
    SOCKET ConnectSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ConnectSocket == INVALID_SOCKET) {
        std::cerr << "socket failed with error: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // 3. Resolve the server address and port
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(std::stoi(DEFAULT_PORT));
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

    // 4. Connect to server
    iResult = connect(ConnectSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr));
    if (iResult == SOCKET_ERROR) {
        std::cerr << "connect failed with error: " << WSAGetLastError() << std::endl;
        closesocket(ConnectSocket);
        WSACleanup();
        return 1;
    }
    
    std::cout << "Connected to server!" << std::endl;

    // 5. Send an initial buffer
    const char* sendbuf = "Hello from the client!";
    iResult = send(ConnectSocket, sendbuf, (int)strlen(sendbuf), 0);
    if (iResult == SOCKET_ERROR) {
        std::cerr << "send failed: " << WSAGetLastError() << std::endl;
        closesocket(ConnectSocket);
        WSACleanup();
        return 1;
    }
    
    // 6. Receive data from the server
    char recvbuf[DEFAULT_BUFLEN];
    iResult = recv(ConnectSocket, recvbuf, DEFAULT_BUFLEN, 0);
    if (iResult > 0) {
        recvbuf[iResult] = '\0';
        std::cout << "Server replied: " << recvbuf << std::endl;
    } else {
        std::cerr << "recv failed: " << WSAGetLastError() << std::endl;
    }

    // 7. Cleanup
    closesocket(ConnectSocket);
    WSACleanup();
    return 0;
}
```

-----

### 🖥️ b. File Transfer

The logic here sends the filename first, then streams the file's contents.

**First, create a sample file named `testfile.txt` in the same directory as your client executable and add some text to it.**

#### `file_server.cpp`

```cpp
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
```

#### `file_client.cpp`

```cpp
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
```

-----

### 🚀 How to Compile and Run (in Windows)

You'll need a C++ compiler like g++ (from MinGW/MSYS2) or the Visual Studio compiler.

#### Using g++ from the Command Line (e.g., Command Prompt or PowerShell):

1.  **Open two terminals** in the directory where you saved the `.cpp` files.
2.  **Compile the programs.** The `-lws2_32` flag is crucial for linking the Winsock library.
    ```bash
    # For the "Hello" program
    g++ hello_server.cpp -o hello_server.exe -lws2_32
    g++ hello_client.cpp -o hello_client.exe -lws2_32

    # For the "File Transfer" program
    g++ file_server.cpp -o file_server.exe -lws2_32
    g++ file_client.cpp -o file_client.exe -lws2_32
    ```
3.  **Run the programs:**
      * **In Terminal 1**, start the server: `.\hello_server.exe` (or `.\file_server.exe`)
      * **In Terminal 2**, start the client: `.\hello_client.exe` (or `.\file_client.exe`)

You'll see the connection messages and the file `received_testfile.txt` will appear in your directory after running the file transfer.