"""Selective Repeat RECEIVER (peer 2). Buffers out-of-order frames, ACKs each frame individually.
python3 sr_receiver.py [port=6200] [lossPercent=20] [totalFrames=10] [windowSize=4]"""
import socket, sys
from javarandom import JavaRandom
a = sys.argv[1:]
port  = int(a[0]) if len(a) > 0 else 6200
loss  = int(a[1]) if len(a) > 1 else 20
total = int(a[2]) if len(a) > 2 else 10
N     = int(a[3]) if len(a) > 3 else 4

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.bind(("", port)); s.settimeout(5.0)
rnd = JavaRandom(5)
buf = [None] * total                                 # receive buffer
rcv_base = 0                                         # next frame to deliver to the application
print(f"SR receiver on UDP {port}, simulated loss {loss}%", flush=True)
while True:
    try:
        data, addr = s.recvfrom(256)
    except socket.timeout:
        if rcv_base >= total: break
        continue
    f = data.decode().split("|", 2)
    seq = int(f[1])
    if rnd.next_int(100) < loss:
        print(f"Frame {seq} LOST (simulated)", flush=True); continue
    if rcv_base - N <= seq < rcv_base + N:           # inside window (or an old one whose ACK was lost)
        if seq >= rcv_base and seq < total and buf[seq] is None:
            buf[seq] = f[2]
            print(f"Frame {seq} received" + ("" if seq == rcv_base else " (buffered, out of order)"), flush=True)
        else:
            print(f"Frame {seq} duplicate -> re-ACK", flush=True)
        s.sendto(f"ACK|{seq}".encode(), addr)        # individual ACK
        print(f"   ACK {seq} sent", flush=True)
        while rcv_base < total and buf[rcv_base] is not None:   # deliver everything now in order
            print(f'   >> delivered to application: "{buf[rcv_base]}"', flush=True)
            rcv_base += 1
print(f"Receiver done. Delivered {rcv_base} frames in order.")
