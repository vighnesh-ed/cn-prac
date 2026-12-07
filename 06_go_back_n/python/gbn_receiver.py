"""Go-Back-N RECEIVER (peer 2). Run first.  python3 gbn_receiver.py [port=6100] [lossPercent=20] [totalFrames=10]"""
import socket, sys
from javarandom import JavaRandom
a = sys.argv[1:]
port  = int(a[0]) if len(a) > 0 else 6100
loss  = int(a[1]) if len(a) > 1 else 20
total = int(a[2]) if len(a) > 2 else 10

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.bind(("", port)); s.settimeout(5.0)
rnd = JavaRandom(3)
expected = 0                                         # receiver window size is 1 in GBN
print(f"GBN receiver on UDP {port}, simulated loss {loss}%", flush=True)
while True:
    try:
        data, addr = s.recvfrom(256)
    except socket.timeout:
        if expected >= total: break
        continue
    seq = int(data.decode().split("|")[1])
    if rnd.next_int(100) < loss:
        print(f"Frame {seq} LOST (simulated)", flush=True); continue
    if seq == expected:
        print(f"Frame {seq} in order -> delivered", flush=True); expected += 1
    else:
        print(f"Frame {seq} OUT OF ORDER (expected {expected}) -> discarded", flush=True)
    s.sendto(f"ACK|{expected}".encode(), addr)       # cumulative ACK = next frame I want
    print(f"   ACK {expected} sent", flush=True)
print(f"Receiver done. Delivered {expected} frames in order.")
