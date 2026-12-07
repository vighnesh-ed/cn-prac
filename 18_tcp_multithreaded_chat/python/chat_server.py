"""MULTITHREADED TCP chat SERVER: one thread per client; every message is broadcast to all other clients.
Usage: python3 chat_server.py [port=5300]"""
import socket, sys, threading

clients = {}                 # name -> file object for writing
lock = threading.Lock()      # protects 'clients' and serialises writes

def broadcast(msg, except_name):                         # caller holds the lock
    for n, f in list(clients.items()):
        if n != except_name:
            try: f.write(msg + "\n"); f.flush()
            except OSError: pass

def handle(conn, addr):
    name = None
    f = conn.makefile("rw", newline="\n", encoding="utf-8")
    try:
        f.write("Enter your name:\n"); f.flush()
        name = f.readline().rstrip("\r\n")
        with lock:
            if not name or not name.strip() or name in clients:
                f.write("Name invalid or taken.\n"); f.flush(); name = None; return
            clients[name] = f
            print(f"{name} joined from /{addr[0]}  (online: {len(clients)})", flush=True)
            broadcast(f"*** {name} joined the chat ***", name)
        for line in f:
            line = line.rstrip("\r\n")
            if line.lower() == "/quit": break
            with lock:
                print(f"[{name}] {line}", flush=True)
                broadcast(f"{name}: {line}", name)
    except OSError as e:
        print(f"Connection error with {name}: {e}", flush=True)
    finally:
        if name is not None:
            with lock:
                if clients.pop(name, None) is not None:
                    print(f"{name} left  (online: {len(clients)})", flush=True)
                    broadcast(f"*** {name} left the chat ***", name)
        try: f.close()
        except OSError: pass
        conn.close()

port = int(sys.argv[1]) if len(sys.argv) > 1 else 5300
srv = socket.socket(); srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("", port)); srv.listen(16)
print(f"Chat server listening on TCP {port}", flush=True)
while True:
    conn, addr = srv.accept()                            # main thread only accepts...
    threading.Thread(target=handle, args=(conn, addr), daemon=True).start()   # ...and hands each client to its own thread
