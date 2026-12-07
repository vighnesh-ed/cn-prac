"""Hamming RECEIVER (peer 2) - detects AND corrects one wrong bit per character.  Run first.
python3 hamming_receiver.py [port=7000] [dataBits=8]"""
import socket, sys
from hamming import decode

port = int(sys.argv[1]) if len(sys.argv) > 1 else 7000
m    = int(sys.argv[2]) if len(sys.argv) > 2 else 8
srv = socket.socket(); srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("", port)); srv.listen(1)
print(f"Hamming receiver waiting on TCP {port} ...")
conn, _ = srv.accept()
line = conn.makefile("r").readline()
text = ""
for cw in line.split():
    ch, err = decode(cw, m)
    if err == 0: print(f"{cw} -> no error      -> '{chr(ch)}'")
    else:        print(f"{cw} -> error at position {err} (from right) CORRECTED -> '{chr(ch)}'")
    text += chr(ch)
print("Recovered message:", text)
