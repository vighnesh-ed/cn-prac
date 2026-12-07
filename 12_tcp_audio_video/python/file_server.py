"""TCP file RECEIVER (server). Works for ANY file type: audio, video, text, image...
Protocol: client sends file name (UTF) -> file size (long) -> raw bytes.  Server replies "OK <bytes>".
Usage: python3 file_server.py [port=5200]    Saved into ./received/   (wire format identical to FileServer.java)"""
import os, socket, sys
from jstream import JStream

port = int(sys.argv[1]) if len(sys.argv) > 1 else 5200
os.makedirs("received", exist_ok=True)
srv = socket.socket(); srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("", port)); srv.listen(5)
print(f"File server listening on TCP {port}", flush=True)
while True:
    conn, addr = srv.accept()
    with conn:
        j = JStream(conn)
        try:
            name = os.path.basename(j.read_utf()); size = j.read_long()
        except EOFError:
            continue
        print(f"Receiving {name} ({size} bytes) from /{addr[0]}", flush=True)
        got = 0
        with open("received/received_" + name, "wb") as fo:
            while got < size:
                chunk = conn.recv(min(4096, size - got))
                if not chunk: break
                fo.write(chunk); got += len(chunk)
        print(f"Saved received/received_{name}  ({got} bytes)" + ("  COMPLETE" if got == size else "  INCOMPLETE"), flush=True)
        j.write_utf(f"OK {got}")
