"""CRC SENDER (peer 1).  python3 crc_sender.py <message> [ip=127.0.0.1] [port=7100] [divisor=10001000000100001] [flipBit=-1]
Default divisor = CRC-16-CCITT (x^16 + x^12 + x^5 + 1).  flipBit = index (0-based, from left) to corrupt, -1 = none."""
import socket, sys
from crc import to_bits, crc_of

a = sys.argv[1:]
msg  = a[0] if len(a) > 0 else "Hello"
ip   = a[1] if len(a) > 1 else "127.0.0.1"
port = int(a[2]) if len(a) > 2 else 7100
div  = a[3] if len(a) > 3 else "10001000000100001"
flip = int(a[4]) if len(a) > 4 else -1

data = to_bits(msg); crc = crc_of(data, div); frame = data + crc
print("Data bits :", data); print("Divisor   :", div); print("CRC       :", crc); print("Frame     :", frame)
if flip >= 0:
    frame = frame[:flip] + ("1" if frame[flip] == "0" else "0") + frame[flip + 1:]
    print(f"Corrupted : {frame}   (bit {flip} flipped)")
with socket.create_connection((ip, port)) as s:
    s.sendall((div + " " + frame + "\n").encode())      # receiver must know the generator polynomial
print("Frame sent.")
