"""Hamming SENDER (peer 1).  python3 hamming_sender.py <message> [ip=127.0.0.1] [port=7000] [dataBits=8] [flipPos=0] [flipChar=0]
flipPos = bit position to flip counted from the RIGHT starting at 1 (0 = no error)."""
import socket, sys
from hamming import encode

a = sys.argv[1:]
msg  = a[0] if len(a) > 0 else "Hi"
ip   = a[1] if len(a) > 1 else "127.0.0.1"
port = int(a[2]) if len(a) > 2 else 7000
m    = int(a[3]) if len(a) > 3 else 8
flip_pos = int(a[4]) if len(a) > 4 else 0
flip_ch  = int(a[5]) if len(a) > 5 else 0

out = []
for i, ch in enumerate(msg):
    cw = encode(ord(ch), m)
    print(f"'{ch}' -> {cw}")
    if i == flip_ch and flip_pos > 0:
        idx = len(cw) - flip_pos
        cw = cw[:idx] + ("1" if cw[idx] == "0" else "0") + cw[idx + 1:]
        print(f"   (error injected at position {flip_pos}) -> {cw}")
    out.append(cw)
line = " ".join(out)
with socket.create_connection((ip, port)) as s:
    s.sendall((line + "\n").encode())
print("Sent:", line)
