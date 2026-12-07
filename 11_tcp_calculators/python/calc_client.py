"""TCP calculator CLIENT with a menu: 1 = arithmetic (part a), 2 = trigonometry (part b), 0 = exit.
Usage: python3 calc_client.py [serverIP=127.0.0.1] [port=5100]"""
import socket, sys
ip   = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
port = int(sys.argv[2]) if len(sys.argv) > 2 else 5100
s = socket.create_connection((ip, port)); f = s.makefile("rw", newline="\n")
print(f"Connected to {ip}:{port}")
while True:
    try: c = input("\n1) Arithmetic  2) Trigonometry  0) Exit : ").strip()
    except EOFError: break
    if c == "0":
        f.write("EXIT\n"); f.flush(); break
    if c == "1":
        op = input("Operation (ADD SUB MUL DIV MOD POW): ").strip()
        x = input("First number : ").strip(); y = input("Second number: ").strip()
        req = f"{op} {x} {y}"
    elif c == "2":
        fn = input("Function (SIN COS TAN ASIN ACOS ATAN): ").strip()
        x = input("Value (degrees for SIN/COS/TAN): ").strip()
        req = f"{fn} {x}"
    else:
        print("Invalid choice."); continue
    f.write(req + "\n"); f.flush()
    print("Server replied:", f.readline().rstrip("\n"))
print("Disconnected.")
s.close()
