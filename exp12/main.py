import ipaddress
import socket

data = input("enter the ipaddress or url:")

try:
    ipaddress.ip_address(data)
    
    host = socket.gethostbyaddr(data)
    
    print(f"host name of the {data} is {host[0]}")
    
except ValueError:
    ip = socket.gethostbyname(data)
    print(f"ip address of {data} is {ip}")
    
except socket.herror:
    print("Unable to resolve the error")