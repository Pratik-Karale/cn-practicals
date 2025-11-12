Here is a guide to capturing and analyzing packets with Wireshark.

This practical has a very important challenge: **Facebook uses HTTPS (encryption)**. This means you *cannot* see the HTTP traffic (your login data) from Facebook. It will all be encrypted as **TLS** or **SSL**.

To complete all parts of your request, we must perform **two separate captures**:
1.  **Capture 1: Facebook (Tasks a & c)**. We will capture TCP traffic to see the encrypted flow and analyze TCP flags.
2.  **Capture 2: An HTTP Website (Tasks b & d)**. We will use a non-secure `http://` website (like **httpforever.com**) to see *unencrypted* HTTP packets, which is what your practical intends for you to analyze.

---

### 🧠 Core Concepts

* **Wireshark:** A network "packet sniffer." It's like a microscope for your network, capturing and displaying all data (packets) that your computer sends and receives.
* **Capture Filter:** A filter you set *before* you start capturing. It tells Wireshark to only save packets that match a rule (e.g., `host 1.2.3.4`). This saves space and makes the file smaller.
* **Display Filter:** A filter you use *after* you capture. It hides packets from view to help you find what you're looking for (e.g., `tcp.port == 80`).
* **HTTPS (HTTP Secure):** This is HTTP encrypted with **TLS/SSL**. It ensures that no one sniffing the network (like you are doing) can read the data. You will see packets labeled **TLSv1.2** or **TLSv1.3**, not **HTTP**.
* **TCP Flags:** These are 1-bit "switches" in a TCP packet's header that control the connection.
    * **SYN (Synchronize):** The "start" flag. Used to initiate and request a new connection.
    * **PSH (Push):** The "push" flag. Tells the receiving computer to immediately "push" this data to the application (e.g., your browser) and not wait for the buffer to fill up. You see this often during active data transfer.
    * **RST (Reset):** The "reset" flag. An abrupt "hang-up." It means the connection is being forcibly terminated, usually because of an error or because one side received a packet it didn't expect.

---

### 🖥️ Part 1: Facebook (Tasks a & c)

#### a. Capture all TCP traffic to/from Facebook
Here, we will capture all TCP packets during a Facebook login and save the file.

1.  **Find Facebook's IP:** First, you need an IP address to filter for.
    * Open your terminal (Linux) or Command Prompt (Windows).
    * Type `ping facebook.com`.
    * Note the IP address that responds (e.g., `157.240.22.35`). 
2.  **Start Wireshark:**
    * Open Wireshark.
    * Select the interface you are using (e.g., "Wi-Fi" or "Ethernet").
    * In the **capture filter** bar, type `host 157.240.22.35` (use the IP you found).
    * Click the blue shark fin to start capturing.
3.  **Perform the Action:**
    * Open a new browser tab.
    * Go to `facebook.com` and log in.
    * Once you are logged in, go back to Wireshark and click the **red stop square**.
4.  **Save the Output File:**
    * Go to **File > Save As...**
    * Save the file as `facebook_tcp.pcapng`.
    * **This file is the answer to Task (a).** You will see a list of packets, mostly labeled **TCP** and **TLS**.

#### c. Write DISPLAY filters for SYN, PSH, and RST

Now, use the `facebook_tcp.pcapng` file you just saved. The total number of packets is shown in the bottom status bar (e.g., "Packets: 1250").

1.  **Total Packets:**
    * Make sure you have no display filter applied.
    * Look at the bottom status bar: `Packets: [Total_Number]`
    * Let's assume your **[Total\_Number] is 1250** for this example.

2.  **Filter for SYN Packets:**
    * **Filter Expression:** `tcp.flags.syn == 1`
    * Type this into the green **display filter** bar and press Enter.
    * Look at the status bar again: `Displayed: [SYN_Number]` (e.g., 20)
    * **Fraction:** (20 / 1250) = 0.016 or **1.6%**

3.  **Filter for PSH Packets:**
    * **Filter Expression:** `tcp.flags.psh == 1`
    * Type this in.
    * Look at the status bar: `Displayed: [PSH_Number]` (e.g., 512)
    * **Fraction:** (512 / 1250) = 0.4096 or **41%**

4.  **Filter for RST Packets:**
    * **Filter Expression:** `tcp.flags.rst == 1`
    * Type this in.
    * Look at the status bar: `Displayed: [RST_Number]` (e.g., 5)
    * **Fraction:** (5 / 1250) = 0.004 or **0.4%**



---

### 🖥️ Part 2: HTTP Website (Tasks b & d)

Now we'll start a *new* capture to see unencrypted HTTP.

#### b. Capture all HTTP traffic
We will capture traffic on **port 80** (the default port for HTTP).

1.  **Start Wireshark:**
    * Open Wireshark (or go to **Capture > Start**).
    * Select your interface.
    * In the **capture filter** bar, type `port 80`.
    * Click the blue shark fin to start.
2.  **Perform the Action:**
    * Open your browser.
    * Go to an `http://` site. **You must type `http://`**.
    * Good examples: `http://httpforever.com/` or `http://example.com/`
    * Click a few links on that site.
    * Go back to Wireshark and click the **red stop square**.
3.  **Save the Output File:**
    * Go to **File > Save As...**
    * Save the file as `http_traffic.pcapng`.
    * **This file is the answer to Task (b).**
4.  **Analyze:**
    * In the display filter bar, type `http`.
    * You can now see the *actual* HTTP packets, like `GET /index.html...` and `200 OK`. Click one to see the unencrypted data in the packet details pane.



#### d. Count TCP vs. HTTP packets (Sent/Received)

Use the `http_traffic.pcapng` file.

1.  **Find Your IP:** Go to your terminal/CMD and type `ipconfig` (Windows) or `ip addr` (Linux) to find your computer's local IP address (e.g., `192.168.1.10`).

2.  **Total TCP Packets:**
    * Apply the display filter: `tcp`
    * Note the total displayed (e.g., 50 packets).
    * **Sent:** `tcp && ip.src == 192.168.1.10` (e.g., 25 packets)
    * **Received:** `tcp && ip.dst == 192.168.1.10` (e.g., 25 packets)

3.  **Total HTTP Packets:**
    * Apply the display filter: `http`
    * Note the total displayed (e.g., 10 packets).
    * **Sent:** `http && ip.src == 192.168.1.10` (e.g., 5 packets, all `GET` requests)
    * **Received:** `http && ip.dst == 192.168.1.10` (e.g., 5 packets, all `200 OK` replies)

> **Why are there fewer HTTP packets than TCP packets?**
> Because the `tcp` filter shows *everything*, including the 3-way handshake (SYN, SYN-ACK, ACK), all the TCP-level acknowledgments (ACK packets) for the data, and the connection teardown (FIN, FIN-ACK). The `http` filter *only* shows the application-layer messages.


if it doesnt work
nslookup facebook.com