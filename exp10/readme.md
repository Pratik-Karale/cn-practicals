This practical is challenging under your constraint because IPsec is a protocol designed to secure traffic **between two different points** (like a remote worker and an office), not for communication on a single machine (like `localhost`).

However, we can complete this practical on one system by **using your computer's built-in VPN client** to connect to a VPN server. This action *generates* IPsec traffic that you can then capture with Wireshark.

**A vital note:** Your practical asks for **AH** and **ESP**. In the real world, **AH is almost never used**. AH (Authentication Header) provides authentication but *no encryption*, which is not useful for privacy. **ESP (Encapsulating Security Payload)** provides *both* authentication and encryption, and it is what 99.9% of all modern IPsec VPNs use.

Therefore, this guide will show you how to capture and study **ESP**, which is the core of modern IPsec. You will not be able to capture AH traffic, as modern systems don't use it.

-----

### 🧠 Core Concepts

  * **IPsec (Internet Protocol Security):** A suite of protocols that secures network communication at the IP layer (Layer 3). It's most commonly used to create VPNs (Virtual Private Networks).
  * **ESP (Encapsulating Security Payload):** This is the "workhorse" of IPsec. It provides **confidentiality (encryption)**, **data origin authentication**, and **integrity** for IP packets. When you see "ESP" in Wireshark, you are seeing the encrypted, secured data.
  * **AH (Authentication Header):** An older IPsec protocol that provides *only* **authentication** and **integrity**. It does *not* encrypt the data. Because it offers no privacy, it is almost never used in modern VPNs.
  * **IKE (Internet Key Exchange):** This is the "negotiation" protocol. Before IPsec (ESP) can start, both sides must securely exchange encryption keys and agree on settings. IKE (often on **UDP port 500** or **UDP port 4500**) handles this setup.

-----

### 💡 Real-World Example

Think of IPsec as an armored truck (ESP) and a notary (IKE).

1.  Your bank (your computer) wants to send gold (your data) to another bank (the VPN server).
2.  First, the two banks must call each other on a special, recorded line (IKE on port 500) to verify their identities and agree on the route and the specific armored truck to use.
3.  Once the plan is set, the bank loads the gold into the armored truck (**ESP**), which drives on the public roads (the internet).
4.  If anyone (with Wireshark) looks at the road, they don't see the gold; they just see an identical, armored truck labeled "ESP." They can't see what's inside, and they can't tamper with it.

-----

### 🖥️ Step-by-Step Solution (Single-System Emulation)

To do this, you need a VPN service that supports the **IKEv2** or **L2TP/IPsec** protocol, which can be configured using your built-in Windows VPN client. (Proprietary apps from providers like NordVPN or ExpressVPN may use OpenVPN or WireGuard, which *do not* use IPsec).

#### 1\. Configure Your Windows VPN Client

1.  Press the Windows key and type **VPN Settings**.
2.  Click **"Add a VPN connection"**.
3.  Fill in the details from your VPN provider:
      * **VPN provider:** Windows (built-in)
      * **Connection name:** My IPsec Test
      * **Server name or address:** (Your VPN provider gives you this)
      * **VPN type:** **IKEv2** or **L2TP/IPsec** (this is the key step\!)
      * **Type of sign-in info:** Username and password
      * Enter the credentials from your provider.
4.  Click **Save**.

#### 2\. Start the Wireshark Capture

1.  Open Wireshark.
2.  Select your main network interface (e.g., "Wi-Fi" or "Ethernet").
3.  In the **capture filter** bar, enter the following filter. This is crucial for reducing noise.
    ```
    udp port 500 or udp port 4500 or esp
    ```
      * `udp port 500` captures the initial IKE key exchange.
      * `udp port 4500` captures the IKE exchange if it's "NAT-T" (very common).
      * `esp` captures the actual encrypted data packets.
4.  Click the blue shark fin to start capturing.

#### 3\. Perform the Action

1.  Go back to your Windows VPN Settings.
2.  Find the "My IPsec Test" connection you created and click **Connect**.
3.  Wait for it to connect successfully.
4.  Once connected, open a Command Prompt and type `ping 8.8.8.8` to generate some traffic over the VPN.

#### 4\. Stop and Analyze the Capture

1.  Go to Wireshark and click the **red stop square**.
2.  You will now have a clean log showing the entire IPsec process.

-----

### 🔬 Analysis: What to Look For

You will see the traffic in two distinct phases.

**Phase 1: The IKE Handshake (The "Negotiation")**

  * **Filter:** `ike`
  * **What you'll see:** A series of packets labeled **IKEv2** (or `ISAKMP` for older L2TP). This is the "negotiation" where your PC and the server are setting up the secure tunnel. You'll see packets like "Security Association," "Key Exchange," and "Authentication." This is IPsec *setting up*.

**Phase 2: The ESP Traffic (The "Encrypted Tunnel")**

  * **Filter:** `esp`
  * **What you'll see:** A stream of packets labeled **ESP**.
  * **This is the core of your practical.** Click on any ESP packet.
  * In the "Packet Details" pane, you will see it contains a payload, but the data is just garbled, unreadable text.
  * **Conclusion:** You have successfully captured IPsec. The fact that the data is unreadable *proves* that the **ESP** protocol is working and **encrypting** your traffic (like the ping to 8.8.8.8). You are seeing the "armored truck," but you cannot see the "gold" inside.
