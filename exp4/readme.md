

### 🧠 Core Concepts

  * **Dynamic Routing:** The process where routers automatically share information with each other to discover networks and update their routing tables. This is much more efficient and scalable than *static routing*, where you must manually tell every router about every network.
  * **Routing Protocol:** The specific "language" or set of rules that routers use to communicate and share this information. We will look at three types.

#### 1\. RIP (Routing Information Protocol)

  * **Type:** Distance-Vector
  * **How it Works:** This is the simplest routing protocol. It finds the "best" path based on a single metric: **hop count** (the number of routers a packet must jump through).
  * **Pros:** Very easy to configure. Low overhead.
  * **Cons:** Not very "smart." It doesn't consider link speed (a slow 1Mbps link is "1 hop," just like a fast 1Gbps link). It has a maximum limit of **15 hops**, making it unusable for large networks. It's also slow to converge (update) when the network changes.
  * **Use Case:** Small, simple networks or for educational purposes.

#### 2\. OSPF (Open Shortest Path First)

  * **Type:** Link-State
  * **How it Works:** This is a much more intelligent and modern protocol. Each router builds a complete "map" (topology) of the entire network. It finds the "best" path using a metric called **cost**, which is based on **bandwidth**. A faster link (like 1Gbps) will have a lower "cost" than a slow link and will be preferred.
  * **Pros:** Very fast, efficient, and scalable. It reacts quickly to network changes.
  * **Cons:** Much more complex to configure than RIP.
  * **Use Case:** This is the most common protocol used *inside* a single organization (an **Interior Gateway Protocol** or IGP). Think of a large university campus, a hospital, or a corporate headquarters.

#### 3\. BGP (Border Gateway Protocol)

  * **Type:** Path-Vector
  * **How it Works:** This is the highly specialized protocol that **runs the entire internet**. Its job is to connect massive, independent networks (called **Autonomous Systems** or AS, like an ISP or a giant company like Google).
  * **How it's different:** BGP doesn't care about hop count or speed. It makes routing decisions based on **policy** (e.g., "Don't send traffic through this country," "This path is cheaper," "Only use this provider as a backup").
  * **Pros:** Infinitely scalable. Enforces business and security policies.
  * **Cons:** Incredibly complex.
  * **Use Case:** This is an **Exterior Gateway Protocol** (EGP) used exclusively to connect different Autonomous Systems, for example, connecting AT\&T to Verizon, or connecting your ISP to Netflix.

-----

### 💡 Real-World Example

  * **RIP:** A small business with 3 or 4 routers that just need to be connected simply. (Largely replaced by OSPF today).
  * **OSPF:** A large university campus with dozens of buildings. OSPF manages all the routes *between* the buildings (e.g., from the Library to the Engineering building) efficiently.
  * **BGP:** The university's main internet connection. The university is one **AS**, and their ISP (like Comcast) is another **AS**. **BGP** is the protocol they use to announce the university's IP addresses to the rest of the world.

-----

### 🖥️ Step-by-Step Solution (Configuring RIP)

We will build a network of 3 routers, each with its own LAN, and connect them using RIP.

#### Part 1: Build the Topology

1.  **Add Routers:** Drag 3 routers (e.g., **4321** or **2911**) onto the workspace in a line (Router0, Router1, Router2).
2.  **Add Switches:** Drag 3 switches (e.g., **2960**) and place one below each router.
3.  **Add PCs:** Drag 3 PCs and place one below each switch (PC0, PC1, PC2).
4.  **Add Router Modules (if using 4321):**
      * Click **Router0** -\> **Physical** tab.
      * Turn the router **OFF** (using the power switch on the image).
      * From the modules list on the left, find **NIM-2T** (this adds 2 serial ports) and drag it into one of the empty slots on the router.
      * Turn the router back **ON**.
      * **Repeat this process for Router1 and Router2.**
5.  **Connect Devices:**
      * Click the **Connections** icon (lightning bolt).
      * **LAN Connections (Copper Straight-Through - solid line):**
          * PC0 (Fa0) -\> Switch0 (Fa0/1)
          * Switch0 (Gi0/1) -\> Router0 (Gi0/0/0)
          * PC1 (Fa0) -\> Switch1 (Fa0/1)
          * Switch1 (Gi0/1) -\> Router1 (Gi0/0/0)
          * PC2 (Fa0) -\> Switch2 (Fa0/1)
          * Switch2 (Gi0/1) -\> Router2 (Gi0/0/0)
      * **WAN Connections (Serial DCE - line with a clock):**
          * Click **Router0** -\> select **Serial0/1/0**.
          * Click **Router1** -\> select **Serial0/1/0**.
          * Click **Router1** -\> select **Serial0/1/1**.
          * Click **Router2** -\> select **Serial0/1/1**.

#### Part 2: Configure IP Addresses

We will use this IP plan:

  * **LAN 0 (PC0/R0):** `192.168.1.0 /24`
  * **LAN 1 (PC1/R1):** `192.168.2.0 /24`
  * **LAN 2 (PC2/R2):** `192.168.3.0 /24`
  * **WAN 0-1 (R0-R1):** `10.0.0.0 /30`
  * **WAN 1-2 (R1-R2):** `20.0.0.0 /30`

<!-- end list -->

1.  **Configure PCs:**

      * **PC0:** Desktop -\> IP Config -\> IP: `192.168.1.10`, Mask: `255.255.255.0`, Gateway: `192.168.1.1`
      * **PC1:** Desktop -\> IP Config -\> IP: `192.168.2.10`, Mask: `255.255.255.0`, Gateway: `192.168.2.1`
      * **PC2:** Desktop -\> IP Config -\> IP: `192.168.3.10`, Mask: `255.255.255.0`, Gateway: `192.168.3.1`

2.  **Configure Router0 (R0) Interfaces (CLI tab):**

    ```
    enable
    configure terminal

    ! LAN Interface
    interface GigabitEthernet0/0/0
    ip address 192.168.1.1 255.255.255.0
    description LAN_for_PC0
    no shutdown
    exit

    ! WAN Interface to R1
    interface Serial0/1/0
    ip address 10.0.0.1 255.255.255.252
    description WAN_to_R1
    clock rate 64000
    no shutdown
    exit
    ```

3.  **Configure Router1 (R1) Interfaces (CLI tab):**

    ```
    enable
    configure terminal

    ! LAN Interface
    interface GigabitEthernet0/0/0
    ip address 192.168.2.1 255.255.255.0
    description LAN_for_PC1
    no shutdown
    exit

    ! WAN Interface to R0
    interface Serial0/1/0
    ip address 10.0.0.2 255.255.255.252
    description WAN_to_R0
    no shutdown
    exit

    ! WAN Interface to R2
    interface Serial0/1/1
    ip address 20.0.0.1 255.255.255.252
    description WAN_to_R2
    clock rate 64000
    no shutdown
    exit
    ```

4.  **Configure Router2 (R2) Interfaces (CLI tab):**

    ```
    enable
    configure terminal

    ! LAN Interface
    interface GigabitEthernet0/0/0
    ip address 192.168.3.1 255.255.255.0
    description LAN_for_PC2
    no shutdown
    exit

    ! WAN Interface to R1
    interface Serial0/1/1
    ip address 20.0.0.2 255.255.255.252
    description WAN_to_R1
    no shutdown
    exit
    ```

*At this point, all link lights should be green. You can ping locally (PC0 to R0) but not across the WAN (PC0 to PC2).*

#### Part 3: Configure RIP Routing

Now we tell each router which networks to "advertise" using RIP.

1.  **On Router0 (R0) CLI:**

    ```
    configure terminal
    router rip
    version 2
    network 192.168.1.0
    network 10.0.0.0
    end
    ```

2.  **On Router1 (R1) CLI:**

    ```
    configure terminal
    router rip
    version 2
    network 192.168.2.0
    network 10.0.0.0
    network 20.0.0.0
    end
    ```

3.  **On Router2 (R2) CLI:**

    ```
    configure terminal
    router rip
    version 2
    network 192.168.3.0
    network 20.0.0.0
    end
    ```

*Note: `version 2` is important as it supports modern subnetting. We only need to add the *directly connected* networks. RIP will automatically share them with its neighbors.*

#### Part 4: Verify the Network

1.  **Wait 30 Seconds:** Give RIP time to converge (share routes).
2.  **Check Routing Table:**
      * Click **Router0** -\> **CLI** tab.
      * Type `show ip route` (you may need to type `end` or `exit` first).
      * You should see routes to `192.168.2.0` and `192.168.3.0` marked with an **[R]**, meaning they were **learned via RIP**.
      * 
3.  **Test with Ping:**
      * Open **PC0**.
      * Go to **Desktop** -\> **Command Prompt**.
      * Type: `ping 192.168.3.10`
      * The first packet may "time out" (this is normal, it's finding the path). The following packets should all be successful **Replies**.

This confirms that PC0 can send a packet to Router0, which (thanks to RIP) knows to forward it to Router1, which in turn knows to forward it to Router2, which delivers it to PC2.