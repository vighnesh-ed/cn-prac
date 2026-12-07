"""TCP file SENDER (client).   Usage: python3 file_client.py <file> [serverIP=127.0.0.1] [port=5200]
  part (a) audio : python3 file_client.py files/sample.wav     (or files/sample.mp3)
  part (b) video : python3 file_client.py files/sample.mp4"""
import os, socket, sys
from jstream import JStream
if len(sys.argv) < 2:
    print("Usage: python3 file_client.py <file> [serverIP] [port]"); sys.exit()
path = sys.argv[1]
ip   = sys.argv[2] if len(sys.argv) > 2 else "127.0.0.1"
port = int(sys.argv[3]) if len(sys.argv) > 3 else 5200
if not os.path.isfile(path):
    print("File not found:", os.path.abspath(path)); sys.exit()
with socket.create_connection((ip, port)) as s:
    j = JStream(s)
    j.write_utf(os.path.basename(path)); j.write_long(os.path.getsize(path))
    sent = 0
    with open(path, "rb") as f:
        while True:
            b = f.read(4096)
            if not b: break
            j.write_bytes(b); sent += len(b)
    print(f"Sent {os.path.basename(path)} ({sent} bytes). Server says: {j.read_utf()}")
