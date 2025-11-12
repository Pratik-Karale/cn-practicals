Here is the Python program for your DNS lookup practical, along with the explanation.

-----

**Estimated Time:** 10-15 minutes (to write and test)

-----

### 🧠 Core Concepts

  * **DNS (Domain Name System):** The "phonebook of the internet." Humans remember names (like `google.com`), but computers talk to each other using numbers (IP addresses like `142.250.179.78`). DNS is the service that translates the name into the number.
  * **Forward Lookup:** The most common DNS query. You provide a **hostname** (like `google.com`), and DNS returns an **IP address**. This is known as an "A Record."
  * **Reverse Lookup:** The opposite query, as you requested. You provide an **IP address** (like `8.8.8.8`), and DNS returns the **hostname** associated with it (like `dns.google`). This is known as a "PTR Record." Not all IP addresses have a reverse lookup record.
  * **Python `socket` Module:** This is a built-in Python library that provides low-level networking functions, including access to the system's DNS resolver.
      * `socket.gethostbyname(hostname)`: Performs a **forward lookup**.
      * `socket.gethostbyaddr(ip_address)`: Performs a **reverse lookup**.

-----

### 💡 Real-World Example

Every time you use the internet, you use DNS:

1.  **Web Browser:** When you type `google.com` into your browser, your computer's first step (before any HTTP request) is to ask a DNS server, "What is the IP address for `google.com`?"
2.  **`ping` Command:** When you run `ping google.com` in your terminal, the *first line* of the output shows the IP address it resolved. This is a forward lookup in action.
3.  **Mail Servers:** When a mail server receives an email, it often performs a *reverse lookup* on the sender's IP address to check if it's a legitimate mail server or a potential spammer.

-----

### 🐍 Step-by-Step Solution (Python Code)

I'll provide a single, robust Python file. It will:

1.  Ask the user for input.
2.  Clean the input (to handle `http://` or trailing slashes).
3.  **Try** to treat it as a hostname (forward lookup).
4.  If that **fails**, it will **try** to treat it as an IP address (reverse lookup).
5.  If both fail, it will report an error.

Here is the complete, commented code.

http://googleusercontent.com/immersive_entry_chip/0

#### How to Run the Program:

1.  **Save the file:** Save the code above as `dns_lookup.py`.
2.  **Open your terminal** (in Ubuntu).
3.  **Run the script:**
    ```bash
    python3 dns_lookup.py
    4.  **Test it (Hostname -> IP):**
    * Enter: `google.com`
    * Output (will vary):
                --- Resolving 'google.com' ---
        ✅ It appears to be a HOSTNAME.
           Hostname: google.com
           IP Address: 142.250.179.78
        5.  **Test it (IP -> Hostname):**
    * Enter: `8.8.8.8`
    * Output:
                --- Resolving '8.8.8.8' ---
        ✅ It appears to be an IP ADDRESS.
           IP Address: 8.8.8.8
           Hostname:   dns.google
        6.  **Test it (Invalid Input):**
    * Enter: `asdfjklasdf`
    * Output:
                --- Resolving 'asdfjklasdf' ---
        ❌ Error: Could not resolve 'asdfjklasdf'.
           Details: Not a valid, known hostname or IP address.
        7.  **Exit:** Press **Ctrl+C** to stop the program.
    ```