import socket
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)       # UDP
s.sendto(b"Hello from CN Lab", ("127.0.0.1", 5005))         # one datagram to port 5005
print("sent")
