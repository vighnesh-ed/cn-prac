"""MULTITHREADED TCP chat CLIENT: main thread reads the keyboard and sends, a second thread prints what the server sends.
Usage: python3 chat_client.py [serverIP=127.0.0.1] [port=5300]       type /quit to leave"""
import socket, sys, threading

ip   = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
port = int(sys.argv[2]) if len(sys.argv) > 2 else 5300
s = socket.create_connection((ip, port))
rf = s.makefile("r", newline="\n", encoding="utf-8")

def receiver():                                          # thread 2: incoming messages
    try:
        for line in rf: print(line.rstrip("\r\n"), flush=True)
    except (OSError, ValueError):
        pass
    print("[connection closed]", flush=True)

t = threading.Thread(target=receiver, daemon=True); t.start()
for line in sys.stdin:                                   # thread 1 (main): keyboard
    line = line.rstrip("\r\n")
    s.sendall((line + "\n").encode())
    if line.lower() == "/quit": break
t.join(1.5)
try: s.shutdown(socket.SHUT_RDWR)
except OSError: pass
s.close()
