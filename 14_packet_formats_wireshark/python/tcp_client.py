import socket
s = socket.create_connection(("127.0.0.1", 5006))           # TCP: SYN, SYN-ACK, ACK
s.sendall(b"Hello from CN Lab")
print(s.recv(100).decode()); s.close()
