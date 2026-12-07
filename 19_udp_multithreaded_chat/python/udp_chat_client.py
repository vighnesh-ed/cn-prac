"""MULTITHREADED UDP chat CLIENT: main thread sends what you type, a second thread prints what arrives.
Usage: python3 udp_chat_client.py <yourName> [serverIP=127.0.0.1] [port=5400]      type /quit to leave"""
import socket, sys, threading, time

name = sys.argv[1] if len(sys.argv) > 1 else "user"
ip   = sys.argv[2] if len(sys.argv) > 2 else "127.0.0.1"
port = int(sys.argv[3]) if len(sys.argv) > 3 else 5400
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)             # random local port = our "address"

def receiver():                                                  # thread 2: receive
    try:
        while True: print(s.recvfrom(1024)[0].decode(), flush=True)
    except OSError:
        pass                                                     # socket closed on quit

threading.Thread(target=receiver, daemon=True).start()
s.sendto(f"JOIN|{name}".encode(), (ip, port))
for line in sys.stdin:                                           # thread 1 (main): send
    line = line.rstrip("\r\n")
    if line.lower() == "/quit": break
    s.sendto(f"MSG|{line}".encode(), (ip, port))
s.sendto(b"QUIT", (ip, port))
time.sleep(0.3)
s.close()
print("[left chat]", flush=True)
