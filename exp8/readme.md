Here is the practical guide to analyzing the performance of HTTP, HTTPS, and FTP using Packet Tracer's Simulation Mode.

In Packet Tracer, "performance" isn't measured in speed (Mbps) but in **protocol overhead**. We will analyze how many steps (packets) each protocol needs to transfer data.

---

**Estimated Time:** 25-30 minutes

---

### 🧠 Core Concepts

* **HTTP (Hypertext Transfer Protocol):** The foundation of the web. It's a simple, fast, request-response protocol. A client (your browser) sends a `GET` request, and the server sends back the website data. Its key "performance" feature is its simplicity, but it is **unencrypted (plaintext)**. Anyone sniffing the network can read all the data. It uses **TCP port 80**.
* **HTTPS (HTTP Secure):** This is not a separate protocol, but standard HTTP delivered over an encrypted **SSL/TLS** (Secure Sockets Layer/Transport Layer Security) tunnel.
    * **Performance Impact:** Before any HTTP data can be sent, the client and server must perform a complex **TLS Handshake** to exchange encryption keys. This involves multiple back-and-forth packets (Client Hello, Server Hello, Certificate, Key Exchange). This handshake adds significant **setup overhead**, making the initial connection slower than HTTP. After the setup, it's very secure. It uses **TCP port 443**.
* **FTP (File Transfer Protocol):** A protocol designed *only* for file transfers. It's unique because it uses **two separate TCP connections**:
    1.  **Control Connection (Port 21):** Stays open the whole time. Used for sending commands (e.g., `USER`, `PASS`, `LIST`, `GET`).
    2.  **Data Connection (Port 20 or a dynamic port):** A *new*, temporary connection is created for *each* file transfer or directory listing (`LIST`).
    * **Performance Impact:** This dual-channel design adds overhead, as a new connection must be established for every file or directory list requested. Like HTTP, it is **unencrypted by default**.

---

### 💡 Real-World Example

* **HTTP:** An old, simple website (e.g., `http://example.com`) that doesn't have a login or a lock icon.
* **HTTPS:** Your online bank, your email, or any site with a 🔒 lock icon. The "S" (secure) is vital for protecting your passwords and private data.
* **FTP:** A web developer uploading website files (HTML, CSS, images) from their computer to the web server that will host the site.

---

### 🖥️ Step-by-Step Solution

#### Part 1: Build the Network

1.  **Add Devices:**
    * Drag one **PC** (PC-PT) onto the workspace.
    * Drag one **Server** (Server-PT) onto the workspace.
    * Drag one **2960 Switch** (under *Network Devices* -> *Switches*) and place it between them.
2.  **Connect Devices:**
    * Click the **Connections** icon (lightning bolt).
    * Select **Copper Straight-Through** (solid black line).
    * Connect **PC0 (FastEthernet0)** to **Switch0 (FastEthernet0/1)**.
    * Connect **Server0 (GigabitEthernet0)** to **Switch0 (GigabitEthernet0/2)**.
    * Wait for all link lights to turn green.



#### Part 2: Configure IP Addresses

1.  **Configure PC0:**
    * Click **PC0** -> **Desktop** tab -> **IP Configuration**.
    * IP Address: `192.168.1.10`
    * Subnet Mask: `255.255.255.0`
2.  **Configure Server0:**
    * Click **Server0** -> **Desktop** tab -> **IP Configuration**.
    * IP Address: `192.168.1.1`
    * Subnet Mask: `255.255.255.0`

#### Part 3: Configure Server Services

1.  Click **Server0** -> **Services** tab.
2.  **HTTP:**
    * Click **HTTP** on the left.
    * Verify that both **HTTP** and **HTTPS** are set to **On**.
    * You don't need to change the files.
3.  **FTP:**
    * Click **FTP** on the left.
    * Verify the service is **On**.
    * Add a sample user:
        * Username: `cisco`
        * Password: `cisco`
        * Check all permissions (Write, Read, Delete, Rename, List).
        * Click **Add**.

#### Part 4: Study and Analyze in Simulation Mode

This is the most important part. Switch from "Realtime" to "Simulation" mode using the tab in the bottom-right corner.

1.  **Set Event Filters:** The simulation panel will appear. It's noisy, so let's filter it.
    * Click **"Show All/None"** to uncheck everything.
    * Click **"Edit Filters"**.
    * Check the boxes for: **HTTP**, **HTTPS**, **FTP**, and **FTP-DATA**.

---

#### 🧪 Analysis 1: HTTP Performance

1.  On **PC0**, click **Desktop** -> **Web Browser**.
2.  In the URL bar, type `http://192.168.1.1` and click **Go**.
3.  **Observe the Simulation:** Click the **"Capture / Forward"** button (the arrow over an envelope) repeatedly.
4.  **Analysis:**
    * You will see a few `TCP` packets first (the 3-way handshake).
    * Then, you will see a single **HTTP** packet (the `GET` request from the PC).
    * The server replies with **HTTP** packets containing the website data.
    * **Conclusion:** The setup is very fast. After the initial TCP handshake, data transfer begins immediately.



---

#### 🧪 Analysis 2: HTTPS Performance

1.  Click **"Reset Simulation"** in the simulation panel.
2.  On **PC0**'s Web Browser, type `https://192.168.1.1` (note the 's') and click **Go**.
3.  **Observe the Simulation:** Click **"Capture / Forward"** repeatedly.
4.  **Analysis:**
    * You will see the initial `TCP` handshake (like HTTP).
    * **BUT...** before any HTTP data is sent, you will now see a *long* series of **HTTPS (TLS)** packets.
    * These packets are the "Client Hello," "Server Hello," "Certificate," and "Key Exchange."
    * *Only after* this entire 10-15 packet handshake is complete will you see the encrypted application data (the webpage) get transferred.
    * **Conclusion:** HTTPS has a significant **performance cost (overhead)** on the *initial connection* due to the complex encryption handshake.



---

#### 🧪 Analysis 3: FTP Performance

1.  Click **"Reset Simulation"**.
2.  On **PC0**, click **Desktop** -> **Command Prompt**.
3.  Type `ftp 192.168.1.1` and press Enter.
4.  **Observe the Simulation:**
    * You will see **FTP** packets (on port 21) for the TCP connection.
5.  In the Command Prompt, type `cisco` and press Enter.
6.  Type `cisco` again and press Enter.
7.  **Observe:** All commands (USER, PASS) are sent as **FTP** packets over that *single* control connection.
8.  Now, type `dir` and press Enter.
9.  **Observe:** A *completely new* connection is created! You will see **FTP-DATA** packets (on port 20) appear. This new connection transfers the directory list and then closes.
10. **Conclusion:** FTP's performance is impacted by its dual-channel design. The control connection is efficient, but it must create an *entirely new* TCP connection for *every single* directory listing or file transfer, which adds significant overhead per-operation.