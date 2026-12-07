"""TCP menu SERVER (port 5000): 1 hello, 2 file transfer, 3 arithmetic, 4 trigonometry, 5 exit.
Same wire format as TCPServer.java, so it works with the Java/C++ clients.   python3 tcp_server.py"""
import math, os, socket
from jstream import JStream, jstr

PORT = 5000

def receive_file(j):
    name = os.path.basename(j.read_utf()); size = j.read_long()
    out = "received_" + name
    got = 0
    with open(out, "wb") as f:
        while got < size:
            chunk = j.s.recv(min(4096, size - got))
            if not chunk: print("Connection closed during file transfer."); break
            f.write(chunk); got += len(chunk)
    print("File received:", out); print("File size:", size, "bytes")

def arithmetic(j):
    a = j.read_double(); b = j.read_double(); op = j.read_utf()
    if op == "+": r = a + b
    elif op == "-": r = a - b
    elif op == "*": r = a * b
    elif op == "/":
        if b == 0: j.write_utf("Error: Division by zero."); return
        r = a / b
    else: j.write_utf("Invalid arithmetic operator."); return
    j.write_utf("Result = " + jstr(r))

def trigonometry(j):
    fn = j.read_utf(); angle = j.read_double()
    rad = angle * 0.017453292519943295
    f = fn.lower()
    if f == "sin": r = math.sin(rad)
    elif f == "cos": r = math.cos(rad)
    elif f == "tan": r = math.tan(rad)
    else: j.write_utf("Invalid trigonometric function."); return
    j.write_utf(f"{fn}({jstr(angle)} degrees) = {jstr(r)}")

print("===== TCP SERVER =====")
srv = socket.socket(); srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("", PORT)); srv.listen(1)
print("Server started."); print(f"Waiting for client on port {PORT}...", flush=True)
conn, addr = srv.accept()
print("Client connected: /" + addr[0], flush=True)
j = JStream(conn); running = True
while running:
    try: choice = j.read_int()
    except EOFError: break
    if choice == 1:
        print("Client says:", j.read_utf()); j.write_utf("Hello Client! Message received by Server.")
    elif choice == 2:
        receive_file(j); j.write_utf("File received successfully by Server.")
    elif choice == 3: arithmetic(j)
    elif choice == 4: trigonometry(j)
    elif choice == 5:
        print("Client requested exit."); j.write_utf("Connection closed."); running = False
    else: j.write_utf("Invalid choice.")
conn.close(); srv.close()
