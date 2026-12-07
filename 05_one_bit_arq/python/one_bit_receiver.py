"""One-bit sliding window (Stop-and-Wait ARQ) - RECEIVER (peer 2). Run this first.
python3 one_bit_receiver.py [port=6000] [lossPercent=25] [totalFrames=6]"""
import socket, sys
from javarandom import JavaRandom
a = sys.argv[1:]
port  = int(a[0]) if len(a) > 0 else 6000
loss  = int(a[1]) if len(a) > 1 else 25
total = int(a[2]) if len(a) > 2 else 6

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.bind(("", port)); s.settimeout(4.0)
rnd = JavaRandom(7)                                  # fixed seed -> same "losses" every run (same as the Java version)
expected = delivered = 0
print(f"Receiver listening on UDP {port} (simulated loss {loss}%)", flush=True)
while True:
    try:
        data, addr = s.recvfrom(1024)
    except socket.timeout:
        if delivered >= total: break
        continue
    f = data.decode().split("|", 2)                  # DATA|bit|text
    bit = int(f[1])
    if rnd.next_int(100) < loss:
        print(f"DATA bit={bit} LOST (simulated) - no ACK sent", flush=True); continue
    if bit == expected:
        print(f'DATA bit={bit} accepted -> delivered: "{f[2]}"', flush=True)
        expected ^= 1; delivered += 1                # flip the expected bit 0 <-> 1
    else:
        print(f"DATA bit={bit} is a DUPLICATE -> discarded, ACK again", flush=True)
    if rnd.next_int(100) < loss:
        print(f"ACK  {bit} LOST (simulated)", flush=True); continue
    s.sendto(f"ACK|{bit}".encode(), addr)
    print(f"ACK  {bit} sent", flush=True)
print(f"Receiver done. Frames delivered in order: {delivered}")
