"""MULTITHREADED UDP chat SERVER. UDP has no connections, so the server remembers each client's (IP, port).
Main thread receives datagrams; a pool of 4 worker threads processes them and broadcasts to everybody else.
Protocol (text datagrams):  JOIN|name   MSG|text   QUIT        Usage: python3 udp_chat_server.py [port=5400]"""
import queue, socket, sys, threading

port = int(sys.argv[1]) if len(sys.argv) > 1 else 5400
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("", port))
clients = {}                      # (ip, port) -> name
lock = threading.Lock()
jobs = queue.Queue()

def send(msg, to):
    try: sock.sendto(msg.encode(), to)
    except OSError as e: print("send failed:", e, flush=True)

def broadcast(msg, except_addr):              # caller holds the lock
    for a in list(clients):
        if a != except_addr: send(msg, a)

def process(frm, text):
    f = text.split("|", 1)
    with lock:
        if f[0] == "JOIN" and len(f) > 1:
            clients[frm] = f[1]
            print(f"{f[1]} joined from /{frm[0]}:{frm[1]}  (online: {len(clients)})", flush=True)
            broadcast(f"*** {f[1]} joined ***", frm)
        elif f[0] == "MSG" and len(f) > 1:
            name = clients.get(frm)
            if name is None: send("Send JOIN|yourname first.", frm); return
            print(f"[{name}] {f[1]}", flush=True)
            broadcast(f"{name}: {f[1]}", frm)
        elif f[0] == "QUIT":
            name = clients.pop(frm, None)
            if name is not None:
                print(f"{name} left  (online: {len(clients)})", flush=True)
                broadcast(f"*** {name} left ***", frm)

def worker():
    while True:
        frm, text = jobs.get()
        process(frm, text)

for _ in range(4): threading.Thread(target=worker, daemon=True).start()
print(f"UDP chat server listening on UDP {port}", flush=True)
while True:
    data, frm = sock.recvfrom(1024)
    jobs.put((frm, data.decode()))                # hand the datagram to a worker thread
