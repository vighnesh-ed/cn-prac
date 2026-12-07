"""Selective Repeat SENDER (peer 1). Each frame has its own timer; only the lost frame is resent.
python3 sr_sender.py [receiverIP=127.0.0.1] [port=6200] [totalFrames=10] [windowSize=4]"""
import socket, sys, time
a = sys.argv[1:]
ip    = a[0] if len(a) > 0 else "127.0.0.1"
port  = int(a[1]) if len(a) > 1 else 6200
total = int(a[2]) if len(a) > 2 else 10
N     = int(a[3]) if len(a) > 3 else 4

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(0.1)                                    # poll every 100 ms
acked = [False] * total; sent_at = [0.0] * total
def send(seq, what):
    s.sendto(f"DATA|{seq}|Message {seq}".encode(), (ip, port))
    print(f"SEND frame {seq} ({what})", flush=True)
base = nxt = 0
while base < total:
    while nxt < base + N and nxt < total:
        send(nxt, "sent"); sent_at[nxt] = time.time(); nxt += 1
    try:
        k = int(s.recvfrom(64)[0].decode().split("|")[1])
        if 0 <= k < total and not acked[k]:
            acked[k] = True; print(f"ACK {k} received", flush=True)
        while base < total and acked[base]: base += 1      # slide window past ACKed frames
        print(f"   window base = {base}", flush=True)
    except socket.timeout:
        pass                                               # check timers below
    for i in range(base, nxt):
        if not acked[i] and time.time() - sent_at[i] > 1.0:
            print(f"TIMEOUT frame {i} -> resend ONLY frame {i}", flush=True)
            send(i, "resent"); sent_at[i] = time.time()
print(f"All {total} frames acknowledged.")
