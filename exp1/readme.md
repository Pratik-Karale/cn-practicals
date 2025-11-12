### 🧠 Core Concepts

* **Network Topology:** This refers to the **physical or logical layout** of a network. It's the "map" of how different nodes (like computers, switches, and routers) are connected to each other.
* **Star Topology:** The most common network topology. All end devices (like PCs and printers) are connected to a central device, typically a **switch** or a hub.
* **Bus Topology (Logical):** An older topology where all devices are connected to a single, shared cable called a "backbone." In modern networks, a **hub** creates a *logical* bus, even though it's cabled like a star. When one device "talks," all other devices "hear" it, but only the intended recipient listens.
* **Ring Topology:** A topology where each device is connected to exactly two other devices, one on either side. Data travels from node to node in a single direction, forming a continuous ring. This is often used for redundancy in backbone networks.
* **Transmission Media:** The physical path or channel through which data is sent from a transmitter to a receiver. This is the "road" the data travels on.
* **Copper Cable:** The most common medium, using electrical signals.
    * **Straight-Through (Solid Line in PT):** Connects *different* types of devices (e.g., PC to Switch).
    * **Crossover (Dashed Line in PT):** Connects *similar* types of devices (e.g., Switch to Switch, PC to PC).
* **Fiber Optic Cable (Orange Line in PT):** Uses pulses of light to transmit data. It's much faster, has a longer range, and is immune to electrical interference.
* **Wireless (Dashed Wave in PT):** Uses radio waves to transmit data, eliminating the need for physical cables to the end device.

---

### 💡 Real-World Example

* **Star:** Your home Wi-Fi setup. Your laptop, phone, and smart TV all connect to a central device (your Wi-Fi router), which acts as the center of the star.
* **Bus (Logical):** Imagine a single party-line phone. When one person talks, everyone on the line can hear them. This is how a hub-based network operates.
* **Ring:** High-speed fiber rings are used by
    Internet Service Providers (ISPs) to connect major sections of a city (a Metropolitan Area Network or MAN). If one cable is cut, data can travel the *other way* around the ring, preventing an outage.
* **Media:**
    * **Copper:** The Ethernet cable connecting your desktop computer to the wall jack or router.
    * **Fiber:** The high-speed internet backbone cables that run under the ocean to connect continents.
    * **Wireless:** Your phone connecting to the Wi-Fi in a coffee shop.

---

### 🖥️ Step-by-Step Solution

We will build four small, separate networks in the same Packet Tracer workspace to demonstrate each concept.

#### Part 1: Star Topology (using a Switch)

This is the most common modern network.

1.  **Add a Switch:**
    * In the bottom-left corner, click **Network Devices**.
    * Click **Switches**.
    * Drag a **2960** switch onto the main workspace.
2.  **Add End Devices:**
    * In the bottom-left, click **End Devices**.
    * Drag **3 PCs** (PC-PT) and place them in a triangle around the switch.
3.  **Connect with Copper Straight-Through Cable:**
    * In the bottom-left, click the **Connections** icon (the lightning bolt).
    * Select the **Copper Straight-Through** cable (the solid black line).
    * Click **PC0** -> select **FastEthernet0**.
    * Click the **Switch** -> select **FastEthernet0/1**.
    * Repeat for the other PCs, connecting them to ports **FastEthernet0/2** and **FastEthernet0/3** on the switch.
    * **Result:** You have a physical Star. The green link lights show a successful connection.



#### Part 2: Logical Bus Topology (using a Hub)

This demonstrates how a bus *behaves* logically, even though it's cabled like a star.

1.  **Add a Hub:**
    * In a new area of your workspace, click **Network Devices**.
    * Click **Hubs**.
    * Drag a **Hub-PT** onto the workspace.
2.  **Add End Devices:**
    * Click **End Devices** and drag **3 more PCs** around the hub.
3.  **Connect with Copper Straight-Through Cable:**
    * Click **Connections** -> select **Copper Straight-Through**.
    * Connect each PC's **FastEthernet0** to a different port on the hub.
    * **Result:** This *looks* like a star, but a hub is a "dumb" device. Any data sent from PC3 will be broadcast out of all other ports, which is the behavior of a logical bus.

#### Part 3: Ring Topology (using Switches)

This demonstrates a redundant physical ring, often used for a network backbone.

1.  **Add Switches:**
    * In a new area, click **Network Devices** -> **Switches**.
    * Drag **3 2960 switches** onto the workspace, placing them in a triangle.
2.  **Connect with Copper Crossover Cable:**
    * Click **Connections**.
    * Select the **Copper Crossover** cable (the *dashed* black line). We use this because we are connecting *like* devices (switch-to-switch).
    * Click **Switch1** -> select **GigabitEthernet0/1**.
    * Click **Switch2** -> select **GigabitEthernet0/1**.
    * Repeat: Connect **Switch2** (Gigabit0/2) to **Switch3** (Gigitbit0/2).
    * Repeat: Connect **Switch3** (Gigabit0/1) to **Switch1** (Gigabit0/2) to complete the ring.
    * **Result:** You will see a physical ring. (Note: One of the lights will turn orange. This is Spanning Tree Protocol (STP) at work, which *intentionally* blocks one path to prevent a data loop. The *physical* topology is still a ring.)

#### Part 4: Demonstrating Fiber and Wireless Media

1.  **Fiber Optic Connection:**
    * We will use two of the switches from our "Ring" (Switch1 and Switch2).
    * Click **Connections**.
    * Select the **Fiber** cable (the orange line).
    * Click **Switch1** -> select **GigabitEthernet0/2** (or any free Gigabit port).
    * Click **Switch2** -> select **GigabitEthernet0/2**.
    * **Result:** You have now connected the two switches with a high-speed fiber link instead of copper. This is used for long-distance or high-bandwidth connections.
2.  **Wireless Connection:**
    * In a new area, click **Network Devices**.
    * Click **Wireless Devices**.
    * Drag a **WAP-PT** (Wireless Access Point) onto the workspace.
    * Click **End Devices**.
    * Drag a **Laptop** onto the workspace.
    * Click on the **Laptop** to open its settings.
    * Go to the **Physical** tab.
    * Turn the laptop **OFF** using the power button (small circle on the side).
    * Drag the wired Ethernet module (in the bottom-right slot) and drop it into the left-hand menu.
    * Drag the **WPC300N** (a wireless module) from the left menu into the empty slot.
    * Turn the laptop back **ON**.
    * Close the laptop's configuration window.
    * **Result:** After a few seconds, a dashed wireless connection will automatically appear, connecting the Laptop to the WAP. This demonstrates a wireless transmission medium.

