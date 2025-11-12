

### 🧠 Core Concepts

First, here are the concepts from your original practical, explaining how the physical part *would* work.

  * **Layer 2 Switch:** A network device that connects devices on a single network (a LAN). It's "smart" because it learns the **MAC Address** (a unique hardware ID) of each connected device. It only forwards data (frames) to the specific port that the recipient is on, unlike a "dumb" hub which shouts to everyone.
  * **Ethernet Cable (Straight-Through):** This is the physical medium. For your practical, you would have prepared a **Straight-Through** cable. This cable type is used to connect *different* types of devices, like a PC (your computer) to a Switch. The wires on both ends are in the same order (e.g., T568B standard).
  * **Cable Tester:** A simple device to check the physical integrity of the cable. You plug both ends in, and it lights up 1-8 to show that all 8 internal wires are correctly connected and not broken.
  * **Static IP Address:** An IP address you assign manually. In a simple LAN setup *without* a router (DHCP server), you must tell each PC its "address" so it can talk to others. To be on the same network, they must have:
    1.  A unique IP (e.g., `192.168.1.10`)
    2.  The same **Subnet Mask** (e.g., `255.255.255.0`), which defines the size of the "local neighborhood."
  * **PING (ICMP):** A command-line utility used to test connectivity. It uses the **Internet Control Message Protocol (ICMP)**. Your PC sends an "ICMP Echo Request" packet. If the destination is online and reachable, it replies with an "ICMP Echo Reply."
  * **Wireshark:** A "packet sniffer" or network protocol analyzer. It's like a microscope for your network, letting you capture and see the *actual* data packets being sent and received.
  * **Loopback Interface (127.0.0.1):** This is the key to our single-PC emulation. It's a "virtual" network adapter that points back to your *own* computer. Its IP address is always `127.0.0.1` (or `localhost`). Pinging it proves your computer's internal networking (the TCP/IP stack) is working correctly.

-----

### 💡 Real-World Example

Think of a small office. All the employee computers (PCs) are connected with Ethernet cables (the **media**) to a **Layer 2 Switch** in a closet. To set them up, the IT admin gives each a unique **Static IP** (PC-1 is 10.0.0.1, PC-2 is 10.0.0.2, etc.) with the same subnet mask.

When PC-1 wants to print, it sends the print job to the printer's IP (10.0.0.5). The switch knows the printer's **MAC address** and sends the data *only* to the printer's port.

If the printer isn't working, the admin will go to PC-1 and use **PING** `10.0.0.5` to test connectivity. If the PING fails, they might use **Wireshark** to see if any packets are being sent at all.

-----

### 🖥️ Step-by-Step Emulation (Single PC Solution)

We will use the **Loopback interface** as our self-contained "virtual LAN." We'll send a PING to ourself and capture it with Wireshark, demonstrating the key software tools.

**Prerequisite:** You must have **Wireshark** installed on your computer.

1.  **Open Wireshark:**
      * Launch the Wireshark application.
      * You will see a list of available network interfaces (e.g., "Wi-Fi," "Ethernet").
2.  **Select the Loopback Interface:**
      * Find the interface named **"Npcap Loopback Adapter"** or "Loopback: lo" (or similar). This is the `127.0.0.1` interface.
      * Double-click it to start the capture.
      * 
3.  **Open Command Prompt:**
      * Press the **Windows key**, type `cmd`, and press **Enter**.
4.  **Run the PING Utility:**
      * In the black command prompt window, type the following command and press **Enter**:
        ```
        ping 127.0.0.1
        ```
      * You will see replies, typically four of them, showing that the ping was successful. This tests the IP configuration and PING utility.
      * 
5.  **Stop the Wireshark Capture:**
      * Go back to the Wireshark window.
      * Click the **red "Stop" square** in the toolbar.
      * You will see a list of packets that were captured. It might look noisy, but we will filter it.
6.  **Analyze the PING Packets:**
      * In the **"Apply a display filter..."** bar at the top of Wireshark, type `icmp` and press **Enter**.
      * This filters out all other traffic and shows *only* the PING packets.
      * You will now clearly see the **"Echo (ping) request"** and **"Echo (ping) reply"** packets.
      * **Info Column:**
          * `Echo (ping) request...` (This is your PC *sending* the ping)
          * `Echo (ping) reply...` (This is your PC *replying* to itself)
      * Click on one of the "request" packets. In the "Packet Details" pane below, you can expand the "Internet Control Message Protocol" section to see the data.

**Conclusion:** By doing this, you have successfully:

  * **Simulated IP Configuration:** Used the pre-configured `127.0.0.1` loopback IP.
  * **Used the PING Utility:** Sent ICMP Echo Requests.
  * **Used Wireshark:** Captured and analyzed the resulting PING packets, proving the test worked.

This is the exact same process you would use on a real network, but instead of pinging `127.0.0.1` and capturing on the Loopback adapter, you would ping a different PC (e.g., `ping 192.168.1.11`) and capture on your "Ethernet" adapter.