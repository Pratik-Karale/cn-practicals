

### 🧠 Core Concepts

  * **LAN (Local Area Network):** A network connecting devices in a small, limited area, like a single office building or home. We will create two of these.
  * **WLAN (Wireless LAN):** A LAN that uses radio waves (Wi-Fi) instead of physical cables to connect devices, all communicating through a central Wireless Access Point (WAP).
  * **WAN (Wide Area Network):** A network that connects multiple, geographically separate LANs. The internet is the largest example of a WAN. We will simulate this by connecting our two LANs.
  * **Router (Layer 3 Device):** A "traffic director" for a network. Its job is to connect *different* networks and route data packets between them. It uses **IP addresses** to decide where to send packets.
  * **Switch (Layer 2 Device):** A device that connects multiple devices *within the same LAN*. It uses **MAC addresses** (hardware addresses) to send data only to the intended recipient on its local network.
  * **Wireless Access Point (WAP):** A device that acts as a bridge between the wired network (connected to a switch or router) and the wireless devices (laptops, phones).
  * **Default Gateway:** This is the "exit door" for a LAN. When a device (like a PC) wants to send a packet to a *different network* (e.g., on the WAN), it sends the packet to its Default Gateway, which is the IP address of its local router.
  * **Packet (PDU):** In Packet Tracer, this is a unit of data (Protocol Data Unit) that we can create and watch as it travels through the network, helping us visualize the data flow.

-----

### 💡 Real-World Example

This setup is the core design for almost any modern business.

Think of a company's main office in **New York (LAN 1)**. All the employee desktop computers are connected with **wired Ethernet cables** to switches for maximum speed and reliability.

That company has a branch office in **London (LAN 2)** that uses a **wireless-first** design. All employees there use laptops and connect to the network via Wi-Fi **(WLAN)**.

A **WAN** (provided by an Internet Service Provider) connects the New York and London offices using **routers** at each site. This setup allows an employee on their wired PC in New York to send a file or message to an employee on their wireless laptop in London.

-----

### 🖥️ Step-by-Step Solution

We will build two networks (LAN 1: Wired, LAN 2: Wireless) and connect them with a WAN.

#### Part 1: Build LAN 1 (The Wired LAN)

1.  **Add Devices:**
      * In the bottom-left corner, click **End Devices**. Drag **1 PC** (PC0) onto the left side of the workspace.
      * Click **Network Devices** -\> **Switches**. Drag **1 2960 Switch** (Switch0) and place it next to PC0.
      * Click **Network Devices** -\> **Routers**. Drag **1 4321 Router** (Router0) and place it above the switch.
2.  **Connect Devices:**
      * Click the **Connections** icon (the lightning bolt).
      * Select the **Copper Straight-Through** cable (solid black line).
      * Click **PC0** -\> select **FastEthernet0**.
      * Click **Switch0** -\> select **FastEthernet0/1**.
      * Select another **Copper Straight-Through** cable.
      * Click **Switch0** -\> select **GigabitEthernet0/1**.
      * Click **Router0** -\> select **GigabitEthernet0/0/0**.
3.  **Configure PC0 IP:**
      * Click on **PC0** -\> **Desktop** tab -\> **IP Configuration**.
      * Set the following **Static** IP:
          * IP Address: `192.168.1.10`
          * Subnet Mask: `255.255.255.0`
          * Default Gateway: `192.168.1.1` (This will be our router's address)
4.  **Configure Router0 (LAN 1 Interface):**
      * Click on **Router0** -\> **CLI** (Command Line Interface) tab.
      * Type `no` to the initial setup dialog and press **Enter** twice.
      * Enter the following commands to configure the "inside" or LAN interface:
        ```
        enable
        configure terminal
        interface GigabitEthernet0/0/0
        ip address 192.168.1.1 255.255.255.0
        description LAN1_Gateway
        no shutdown
        exit
        ```
      * The link light on the cable to the switch will turn green.

#### Part 2: Build LAN 2 (The Wireless LAN)

1.  **Add Devices:**
      * On the right side of the workspace, click **End Devices**. Drag **1 Laptop** (Laptop0).
      * Click **Network Devices** -\> **Wireless Devices**. Drag **1 WAP-PT** (AccessPoint0).
      * Click **Network Devices** -\> **Routers**. Drag another **4321 Router** (Router1) and place it above the WAP.
2.  **Configure Laptop0 for Wireless:**
      * Click **Laptop0** -\> **Physical** tab.
      * Turn the laptop **OFF** (click the small power button on the laptop image).
      * Drag the wired port (looks like a black rectangle) out of the laptop's slot and drop it onto the modules list on the left.
      * Drag the **WPC300N** (a wireless module) from the left menu into the now-empty slot.
      * Turn the laptop back **ON**.
      * Close the window. After a few seconds, a dashed wireless connection will appear between the Laptop and the WAP.
3.  **Connect WAP and Router:**
      * Click **Connections** -\> **Copper Straight-Through**.
      * Click **AccessPoint0** -\> select **Port 0**.
      * Click **Router1** -\> select **GigabitEthernet0/0/0**.
4.  **Configure Laptop0 IP:**
      * Click **Laptop0** -\> **Desktop** tab -\> **IP Configuration**.
      * Set the following **Static** IP:
          * IP Address: `192.168.2.10`
          * Subnet Mask: `255.255.255.0`
          * Default Gateway: `192.168.2.1` (This will be Router1's address)
5.  **Configure Router1 (LAN 2 Interface):**
      * Click **Router1** -\> **CLI** tab.
      * Type `no` and press **Enter** twice.
      * Enter the following commands:
        ```
        enable
        configure terminal
        interface GigabitEthernet0/0/0
        ip address 192.168.2.1 255.255.255.0
        description LAN2_Gateway
        no shutdown
        exit
        ```

#### Part 3: Connect the WAN (Link the Routers)

1.  **Connect Routers:**
      * Click **Connections**.
      * Select the **Copper Crossover** cable (dashed black line).
      * Click **Router0** -\> select **GigabitEthernet0/0/1**.
      * Click **Router1** -\> select **GigabitEthernet0/0/1**.
2.  **Configure WAN Interfaces (CLI):**
      * **On Router0 (CLI):** (This is the "outside" or WAN-facing port)
        ```
        configure terminal
        interface GigabitEthernet0/0/1
        ip address 10.0.0.1 255.255.255.0
        description WAN_Link_to_R1
        no shutdown
        exit
        ```
      * **On Router1 (CLI):**
        ```
        configure terminal
        interface GigabitEthernet0/0/1
        ip address 10.0.0.2 255.255.255.0
        description WAN_Link_to_R0
        no shutdown
        exit
        ```
      * The link lights on the crossover cable will turn green.

#### Part 4: Teach Routers How to Reach Each Other (Static Routing)

The routers only know about their *directly connected* networks. We must tell them how to reach the *other* LAN.

1.  **On Router0 (CLI):** (Tell it how to reach LAN 2)
    ```
    configure terminal
    ip route 192.168.2.0 255.255.255.0 10.0.0.2
    end
    ```
    *(This command means: "To reach the `192.168.2.0` network, send the packet to the router at `10.0.0.2`.")*
2.  **On Router1 (CLI):** (Tell it how to reach LAN 1)
    ```
    configure terminal
    ip route 192.168.1.0 255.255.255.0 10.0.0.1
    end
    ```
    *(This command means: "To reach the `192.168.1.0` network, send the packet to the router at `10.0.0.1`.")*

#### Part 5: Demonstrate Packet Transfer (Simulation Mode)

This is where we see it all work.

1.  **Switch to Simulation Mode:** In the bottom-right corner of the workspace, click the **Simulation** tab.
2.  **Edit Filters:** By default, it shows all packet types, which is confusing.
      * Click the **"Show All/None"** button. (All boxes will uncheck).
      * Click **"Edit Filters"** -\> **"IPv4"** tab -\> Check the box for **"ICMP"**.
      * Close the filters window. Now, we will only see PING packets.
3.  **Create the Packet:** In the top toolbar, click the **"Add Simple PDU"** icon (looks like an open envelope).
      * Your cursor will change to an envelope.
      * Click **PC0** (in LAN 1) as the source.
      * Click **Laptop0** (in LAN 2) as the destination.
4.  **Watch the Packet:**
      * A small envelope (an ICMP packet) appears on PC0.
      * Click the **"Play"** button (or click the "Capture / Forward" button with the arrow repeatedly for a step-by-step view).
      * **Observe the packet's journey:**
        1.  PC0 -\> Switch0
        2.  Switch0 -\> Router0 (PC0 sends it to its **Default Gateway**)
        3.  Router0 -\> Router1 (Router0 **routes** the packet across the **WAN**)
        4.  Router1 -\> AccessPoint0 (Router1 routes it to the local wireless LAN)
        5.  AccessPoint0 -\> Laptop0 (The packet arrives at its destination\!)
      * The packet will then make the **return journey** (the "Ping Reply") all the way back to PC0 to confirm success. The event list will show a green checkmark.
