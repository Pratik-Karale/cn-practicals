Here is the guide for your practical on analyzing the SSL/TLS protocol.

---

**Estimated Time:** 15-20 minutes

---

### 🧠 Core Concepts

* **SSL vs. TLS:** **SSL (Secure Sockets Layer)** is the old, deprecated name for the protocol. The modern, active protocol is **TLS (Transport Layer Security)**. While you are "studying SSL," Wireshark will correctly label the packets as **TLSv1.2** or **TLSv1.3**. They are conceptually the same thing: a protocol to secure internet traffic.
* **The 3 Goals of TLS:**
    1.  **Encryption:** Hides the data. It ensures that if someone (like you with Wireshark) "sniffs" the traffic, they cannot read the sensitive information (like passwords, credit card numbers, or session cookies).
    2.  **Authentication:** Proves the server is who it claims to be. When your browser connects to `mybank.com`, the TLS handshake involves the server presenting a **Certificate** (like a digital ID card) to prove it is *actually* `mybank.com` and not an imposter.
    3.  **Integrity:** Ensures the data has not been modified in transit.
* **The TLS Handshake:** This is the "negotiation" that happens *before* any encrypted data is sent. It's the most important part of your analysis. Your browser (client) and the website (server) must agree on the rules, like what encryption "language" (cipher suite) to use, and exchange the keys for that encryption.
* **Application Data:** After the handshake is complete, you will see packets simply labeled "Application Data." This *is* the encrypted website content (the HTML, images, etc.). **You will not be able to read this data**, and that is the whole point! Seeing "Application Data" proves the encryption is working.

---

### 💡 Real-World Example

The TLS handshake is like having a private, secret conversation at a public bank counter.

1.  You (Client) go to a teller (Server) and say, "Hi, I'd like to talk privately. I can speak these codes..." (**Client Hello**)
2.  The teller says, "Great, let's use *this* specific code." (**Server Hello**)
3.  You say, "Prove you're a real teller for this bank."
4.  The teller shows you their official bank ID (`Certificate`).
5.  You check the ID, see it's valid, and then you both establish a secret code word (the encryption key) that no one else can understand (**Key Exchange**).
6.  *Only then* do you start telling them your account number and password (the **Application Data**).

---

### 🖥️ Step-by-Step Solution

#### 1. Start the Wireshark Capture

1.  Close all extra browser tabs and any other apps that use the internet. This will reduce the "noise" in your capture.
2.  Open **Wireshark**.
3.  Find your main network interface (e.g., "Wi-Fi" or "Ethernet") and double-click it to start the capture.
4.  **Important:** In the **capture filter** bar (not the display filter), type `tcp port 443` and press Enter. This will *only* capture traffic to and from the secure HTTPS port, making your log much cleaner.

#### 2. Perform the Action

1.  Open a **new** web browser tab (an "Incognito" or "Private" window is even better, as it avoids a cached connection).
2.  Visit any secure website, such as `https://www.wikipedia.org` or `https://www.google.com`. (Banking sites often have extra security that can make the capture harder to read).
3.  Wait for the page to fully load.

#### 3. Stop and Analyze the Capture

1.  Go back to Wireshark and click the **red stop square** button.
2.  You will still have many packets. In the green **display filter** bar at the top, type `tls` and press Enter.
3.  This filter shows you *only* the TLS handshake and data packets, hiding all the low-level TCP acknowledgments.

#### 4. What to Look For (The "Study")

Now, read the **Info** column from top to bottom. You are looking for the "conversation" (the handshake):

* **Packet 1: `Client Hello`**
    * This is your browser (the Client) starting the conversation.
    * Click this packet. In the "Packet Details" pane below, expand the "Transport Layer Security" section.
    * You can see the **TLS version** your browser supports (e.g., 1.3, 1.2) and a long list of **Cipher Suites** it's willing to use.
* **Packet 2: `Server Hello`**
    * This is the server (e.g., Wikipedia) replying.
    * Click this packet. You will see it has *chosen* one cipher suite from your browser's list.
* **Packet 3: `Certificate`**
    * This is the most important part for authentication.
    * The server sends its digital ID (its SSL certificate). You can expand this and see who it was issued to (e.g., `*.wikipedia.org`) and who issued it (the Certificate Authority, e.g., "Let's Encrypt").
* **Packet 4 & 5: `Key Exchange` / `Change Cipher Spec`**
    * These are the final, complex steps where the client and server use the certificate's public key to securely generate a new, temporary *session key* that they will use to encrypt the rest of the data.
* **Subsequent Packets: `Application Data`**
    * This is it! This is the encrypted HTML of the webpage.
    * Click one. Look in the details pane. You will just see a long string of garbled, meaningless data.
    * **This is your practical's conclusion:** The SSL/TLS protocol has successfully *encrypted* the application data, and you have just proven that you cannot "sniff" the data from a secure website.

