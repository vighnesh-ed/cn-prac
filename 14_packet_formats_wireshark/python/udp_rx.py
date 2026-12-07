import socket
r = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
r.bind(("127.0.0.1", 5005))
print("listening on UDP 5005 ...", flush=True)
data, addr = r.recvfrom(1024)
print("got", data.decode(), "from", f"{addr[0]}:{addr[1]}")
