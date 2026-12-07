"""One-bit sliding window (Stop-and-Wait ARQ) - SENDER (peer 1).
python3 one_bit_sender.py [receiverIP=127.0.0.1] [port=6000] [totalFrames=6]"""
import socket, sys
a = sys.argv[1:]
ip    = a[0] if len(a) > 0 else "127.0.0.1"
port  = int(a[1]) if len(a) > 1 else 6000
total = int(a[2]) if len(a) > 2 else 6

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(1.0)                                    # retransmission timer = 1 second
bit = 0                                              # window size 1 -> sequence number is a single bit
for i in range(total):
    frame = f"DATA|{bit}|Message {i}".encode()
    acked = False
    while not acked:
        s.sendto(frame, (ip, port))
        print(f"SEND  frame {i} (seq bit {bit})", flush=True)
        try:
            ack = s.recvfrom(64)[0].decode()         # wait for the ACK (max 1 s)
            if ack == f"ACK|{bit}":
                print(f"ACK   received: {ack}  -> next frame", flush=True); acked = True
            else:
                print(f"IGNORE stale {ack}", flush=True)
        except socket.timeout:
            print(f"TIMEOUT -> retransmit frame {i}", flush=True)
    bit ^= 1                                         # flip 0 <-> 1 for the next frame
print(f"All {total} frames delivered and acknowledged.")
