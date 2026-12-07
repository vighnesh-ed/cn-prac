import socket
srv = socket.socket(); srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("127.0.0.1", 5006)); srv.listen(1)
print("TCP server waiting on 127.0.0.1:5006 ...", flush=True)
c, a = srv.accept(); print("got", c.recv(100).decode()); c.sendall(b"ack from server"); c.close()
