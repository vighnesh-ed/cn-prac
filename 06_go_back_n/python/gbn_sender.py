"""Go-Back-N SENDER (peer 1).  python3 gbn_sender.py [receiverIP=127.0.0.1] [port=6100] [totalFrames=10] [windowSize=4]"""
import socket, sys
a = sys.argv[1:]
ip    = a[0] if len(a) > 0 else "127.0.0.1"
port  = int(a[1]) if len(a) > 1 else 6100
total = int(a[2]) if len(a) > 2 else 10
N     = int(a[3]) if len(a) > 3 else 4

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(1.0)                                    # timer for the oldest unACKed frame
base = nxt = 0                                       # base = oldest unACKed, nxt = next to send
while base < total:
    while nxt < base + N and nxt < total:            # fill the window
        s.sendto(f"DATA|{nxt}|Message {nxt}".encode(), (ip, port))
        print(f"SEND frame {nxt}   window [{base}..{base + N - 1}]", flush=True)
        nxt += 1
    try:
        ack = int(s.recvfrom(64)[0].decode().split("|")[1])
        if ack > base: base = ack                    # cumulative ACK slides the window
        print(f"ACK {ack} received -> base = {base}", flush=True)
    except socket.timeout:
        print(f"TIMEOUT -> go back, resend from frame {base}", flush=True)
        nxt = base                                   # retransmit the whole window
print(f"All {total} frames acknowledged.")
