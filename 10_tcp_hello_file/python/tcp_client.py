"""TCP menu CLIENT.   python3 tcp_client.py [serverIP=127.0.0.1] [port=5000]
(Java version has the IP as a constant; here it is a command-line argument.)"""
import os, socket, sys
from jstream import JStream

ip   = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
port = int(sys.argv[2]) if len(sys.argv) > 2 else 5000
print("===== TCP CLIENT =====")
s = socket.create_connection((ip, port)); j = JStream(s)
print("Connected to server.")
running = True
while running:
    print("\n===== TCP PRACTICAL MENU =====\n1. Say Hello\n2. File Transfer\n3. Arithmetic Calculator\n4. Trigonometry Calculator\n5. Exit")
    try: choice = int(input("Enter your choice: ").strip())
    except (EOFError, ValueError): break
    j.write_int(choice)
    if choice == 1:
        j.write_utf(input("Enter message: ")); print("Server:", j.read_utf())
    elif choice == 2:
        path = input("Enter file path: ")
        if not os.path.isfile(path):
            print("File not found.")
            j.write_utf("none"); j.write_long(0)             # keep the protocol in step: name + size 0
            print("Server:", j.read_utf()); continue
        j.write_utf(os.path.basename(path)); j.write_long(os.path.getsize(path))
        with open(path, "rb") as f:
            while True:
                b = f.read(4096)
                if not b: break
                j.write_bytes(b)
        print("File sent successfully."); print("Server:", j.read_utf())
    elif choice == 3:
        a = float(input("Enter first number: ")); b = float(input("Enter second number: "))
        op = input("Enter operator (+, -, *, /): ").strip()
        j.write_double(a); j.write_double(b); j.write_utf(op); print("Server:", j.read_utf())
    elif choice == 4:
        fn = input("Enter function (sin/cos/tan): ").strip(); ang = float(input("Enter angle in degrees: "))
        j.write_utf(fn); j.write_double(ang); print("Server:", j.read_utf())
    elif choice == 5:
        print(j.read_utf()); running = False
    else:
        print(j.read_utf())
s.close()
