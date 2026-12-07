"""CRC RECEIVER (peer 2): DETECTS errors (remainder != 0) and tries to CORRECT a single-bit error
by flipping each bit in turn until the remainder becomes zero.   python3 crc_receiver.py [port=7100]  (run first)"""
import socket, sys
from crc import remainder, ok, to_text

port = int(sys.argv[1]) if len(sys.argv) > 1 else 7100
srv = socket.socket(); srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("", port)); srv.listen(1)
print(f"CRC receiver waiting on TCP {port} ...")
conn, _ = srv.accept()
div, frame = conn.makefile("r").readline().split()
r = len(div) - 1
print("Received frame :", frame)
print("Remainder      :", remainder(frame, div))
if ok(frame, div):
    print("RESULT: no error detected.")
else:
    print("RESULT: ERROR DETECTED (remainder is not zero).")
    fixed = False
    for i in range(len(frame)):                          # single-bit correction by trial
        t = frame[:i] + ("1" if frame[i] == "0" else "0") + frame[i + 1:]
        if ok(t, div):
            print(f"CORRECTED: flipping bit {i} gives remainder 0.")
            frame = t; fixed = True; break
    if not fixed:
        print("Could not correct (more than one bit wrong) -> ask for retransmission.")
print("Message        :", to_text(frame[:len(frame) - r]))
