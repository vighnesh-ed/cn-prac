"""TCP calculator SERVER. One request per line:
  arithmetic :  ADD 12 5 | SUB 12 5 | MUL 12 5 | DIV 12 5 | MOD 12 5 | POW 2 10
  trigonometry: SIN 30 | COS 60 | TAN 45 | ASIN 0.5 | ACOS 0.5 | ATAN 1      (angles in DEGREES)
Usage: python3 calc_server.py [port=5100]     (same protocol as CalcServer.java)"""
import math, socket, sys
from jstream import jstr

D2R = 0.017453292519943295; R2D = 57.29577951308232

def compute(line):
    try:
        t = line.split()
        op = t[0].upper(); a = float(t[1]); b = float(t[2]) if len(t) > 2 else 0.0
    except (IndexError, ValueError):
        return "ERROR: use  OP number [number]"
    try:
        if op == "ADD": r = a + b
        elif op == "SUB": r = a - b
        elif op == "MUL": r = a * b
        elif op == "DIV":
            if b == 0: return "ERROR: division by zero"
            r = a / b
        elif op == "MOD":
            if b == 0: return "ERROR: division by zero"
            r = math.fmod(a, b)
        elif op == "POW": r = math.pow(a, b)
        elif op == "SIN": r = math.sin(a * D2R)
        elif op == "COS": r = math.cos(a * D2R)
        elif op == "TAN":
            if abs(math.fmod(a, 180)) == 90: return "ERROR: tan undefined"
            r = math.tan(a * D2R)
        elif op == "ASIN": r = math.asin(a) * R2D
        elif op == "ACOS": r = math.acos(a) * R2D
        elif op == "ATAN": r = math.atan(a) * R2D
        else: return "ERROR: unknown operation " + op
    except (ValueError, OverflowError):
        return "ERROR: invalid input"
    if r != r: return "ERROR: invalid input"
    if abs(r) < 1e12: r = math.floor(r * 1e6 + 0.5) / 1e6   # 6 decimals (also turns 6.1E-17 into 0)
    if r == math.floor(r) and abs(r) < 1e15: return str(int(r))
    return jstr(r)

port = int(sys.argv[1]) if len(sys.argv) > 1 else 5100
srv = socket.socket(); srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("", port)); srv.listen(5)
print(f"Calculator server listening on TCP {port}", flush=True)
while True:
    conn, addr = srv.accept()
    print("Client connected: /" + addr[0], flush=True)
    with conn, conn.makefile("rw", newline="\n") as f:
        for line in f:
            line = line.rstrip("\r\n")
            if line.upper() == "EXIT": break
            reply = compute(line)
            print(f"Request: {line}  ->  {reply}", flush=True)
            f.write(reply + "\n"); f.flush()
    print("Client disconnected.", flush=True)
