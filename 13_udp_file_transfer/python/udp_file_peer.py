"""UDP peer-to-peer file transfer (port 5000, 1024-byte datagrams): 1 send, 2 receive, 3 exit.
First datagram = file name, then the data; a datagram shorter than 1024 bytes = last one
(an empty datagram is sent when the size is an exact multiple of 1024).  Same protocol as UDPFilePeer.java."""
import os, socket

PORT = 5000; BUFFER_SIZE = 1024

def send_file():
    ip = input("Enter receiver IP: "); path = input("Enter file path: ")
    if not os.path.exists(path):
        print("File not found!"); return
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    name = os.path.basename(path)
    s.sendto(name.encode(), (ip, PORT))
    print("Filename sent:", name)
    packet = 0
    with open(path, "rb") as f:
        while True:
            b = f.read(BUFFER_SIZE)
            if not b: break
            s.sendto(b, (ip, PORT)); packet += 1
            print(f"Packet {packet} sent - {len(b)} bytes")
    if os.path.getsize(path) % BUFFER_SIZE == 0:
        s.sendto(b"", (ip, PORT))                             # empty datagram = end marker
    s.close()
    print("\nFile transfer completed.\nTotal packets sent:", packet)

def receive_file():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    s.bind(("", PORT))
    print("\nWaiting for file...\nListening on UDP port", PORT, flush=True)
    name = s.recvfrom(BUFFER_SIZE)[0].decode()
    print("Receiving:", name)
    os.makedirs("received", exist_ok=True)
    out = os.path.join("received", "received_" + name)
    packet = 0
    with open(out, "wb") as fo:
        while True:
            data = s.recvfrom(BUFFER_SIZE)[0]
            fo.write(data); packet += 1
            print(f"Packet {packet} received - {len(data)} bytes")
            if len(data) < BUFFER_SIZE: break                 # shorter than a full packet = the last one
    s.close()
    print("\nFile received successfully.\nSaved at:", os.path.abspath(out), "\nTotal packets received:", packet)

while True:
    print("\n==============================\n UDP PEER-TO-PEER FILE APP\n==============================\n1. Send File\n2. Receive File\n3. Exit")
    try: choice = int(input("Enter choice: "))
    except (EOFError, ValueError): break
    if choice == 1: send_file()
    elif choice == 2: receive_file()
    elif choice == 3: print("Program terminated."); break
    else: print("Invalid choice.")
