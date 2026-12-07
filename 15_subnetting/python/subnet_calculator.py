"""
Subnet calculator (plain bit arithmetic - no ipaddress module, so you can explain every step in the exam).

  python subnet_calculator.py info  192.168.10.77/26
  python subnet_calculator.py split 192.168.10.0/24 4            # 4 equal subnets (FLSM)
  python subnet_calculator.py vlsm  192.168.1.0/24 100 50 25 2   # subnets sized by host requirement (VLSM)
  python subnet_calculator.py                                    # interactive menu
"""
import sys

def to_int(s):  a, b, c, d = map(int, s.split(".")); return (a << 24) | (b << 16) | (c << 8) | d
def to_str(n):  return ".".join(str((n >> s) & 255) for s in (24, 16, 8, 0))
def mask_of(p): return (0xFFFFFFFF << (32 - p)) & 0xFFFFFFFF if p else 0

def parse(cidr):
    ip, p = cidr.split("/")
    p = int(p)
    if not 0 <= p <= 32: raise ValueError("prefix must be 0-32")
    for o in ip.split("."):
        if not 0 <= int(o) <= 255: raise ValueError("bad octet " + o)
    return to_int(ip), p

def describe(net, p):
    mask = mask_of(p)
    broadcast = net | (~mask & 0xFFFFFFFF)
    hosts = max((1 << (32 - p)) - 2, 0) if p < 31 else (2 if p == 31 else 1)
    return {"network": to_str(net), "mask": to_str(mask), "wildcard": to_str(~mask & 0xFFFFFFFF), "broadcast": to_str(broadcast),
            "first": to_str(net + 1) if p < 31 else to_str(net), "last": to_str(broadcast - 1) if p < 31 else to_str(broadcast), "hosts": hosts}

def cls(ip):
    f = ip >> 24
    return "A" if f < 128 else "B" if f < 192 else "C" if f < 224 else "D (multicast)" if f < 240 else "E"

def info(cidr):
    ip, p = parse(cidr)
    mask = mask_of(p); net = ip & mask
    d = describe(net, p)
    print(f"Address        : {to_str(ip)}/{p}   (class {cls(ip)})")
    print(f"Binary address : {'.'.join(format((ip >> s) & 255, '08b') for s in (24, 16, 8, 0))}")
    print(f"Binary mask    : {'.'.join(format((mask >> s) & 255, '08b') for s in (24, 16, 8, 0))}")
    print(f"Subnet mask    : {d['mask']}      Wildcard: {d['wildcard']}")
    print(f"Network address: {d['network']}   (IP AND mask)")
    print(f"Broadcast      : {d['broadcast']}")
    print(f"Host range     : {d['first']} - {d['last']}")
    print(f"Usable hosts   : {d['hosts']}   (2^{32 - p} - 2)")

def row(i, net, p, label=""):
    d = describe(net, p)
    print(f"{i:<3}{label:<10}{d['network']+'/'+str(p):<19}{d['mask']:<17}{d['first']+' - '+d['last']:<33}{d['broadcast']:<16}{d['hosts']}")

HEAD = f"{'#':<3}{'need':<10}{'Network':<19}{'Mask':<17}{'Usable range':<33}{'Broadcast':<16}Hosts"

def split(cidr, n):
    ip, p = parse(cidr)
    bits = 0
    while (1 << bits) < n: bits += 1                      # borrow bits: 2^bits >= n
    newp = p + bits
    if newp > 30: print("Cannot split that far."); return
    print(f"Borrow {bits} bit(s) -> /{p} becomes /{newp}; {1 << bits} subnets of {(1 << (32 - newp)) - 2} hosts each\n")
    print(HEAD)
    base = ip & mask_of(p)
    for i in range(1 << bits): row(i + 1, base + i * (1 << (32 - newp)), newp)

def vlsm(cidr, needs):
    ip, p = parse(cidr)
    base = ip & mask_of(p); cur = base; end = base + (1 << (32 - p))
    print(HEAD)
    for i, h in enumerate(sorted(needs, reverse=True)):   # biggest requirement first = no wasted space
        hb = 2
        while (1 << hb) - 2 < h: hb += 1                  # host bits so that 2^hb - 2 >= h
        size = 1 << hb
        if cur + size > end: print(f"-- not enough space for {h} hosts"); return
        row(i + 1, cur, 32 - hb, str(h)); cur += size
    print(f"\nUnused space left: {end - cur} addresses")

def menu():
    while True:
        c = input("\n1) Subnet info  2) Split into N equal subnets  3) VLSM  0) Exit : ").strip()
        if c == "0": break
        if c == "1": info(input("IP/prefix (e.g. 192.168.10.77/26): ").strip())
        elif c == "2": split(input("Network/prefix: ").strip(), int(input("Number of subnets: ")))
        elif c == "3": vlsm(input("Network/prefix: ").strip(), [int(x) for x in input("Hosts per subnet, space separated: ").split()])

if __name__ == "__main__":
    a = sys.argv[1:]
    if not a: menu()
    elif a[0] == "info": info(a[1])
    elif a[0] == "split": split(a[1], int(a[2]))
    elif a[0] == "vlsm": vlsm(a[1], [int(x) for x in a[2:]])
    else: print(__doc__)
