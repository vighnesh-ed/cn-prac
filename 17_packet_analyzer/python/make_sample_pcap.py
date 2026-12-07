"""Builds sample_capture.pcap (and sample_capture.pcapng) with correct headers/checksums:
ARP request, ICMP echo, TCP SYN / SYN-ACK / data, UDP datagram. Lets you test the analyzer without Wireshark."""
import struct, socket

def csum(b):
    if len(b) % 2: b += b"\0"
    s = sum(struct.unpack("!%dH" % (len(b) // 2), b)); s = (s & 0xFFFF) + (s >> 16); s = (s & 0xFFFF) + (s >> 16)
    return ~s & 0xFFFF
def mac(s): return bytes.fromhex(s.replace(":", ""))
def ip4(s): return socket.inet_aton(s)

A_MAC, B_MAC = "aa:bb:cc:00:00:01", "aa:bb:cc:00:00:02"
A_IP, B_IP = "192.168.1.10", "192.168.1.20"

def eth(dst, src, et, payload): return mac(dst) + mac(src) + struct.pack("!H", et) + payload
def ipv4(src, dst, proto, payload, ident=1, ttl=64):
    h = struct.pack("!BBHHHBBH4s4s", 0x45, 0, 20 + len(payload), ident, 0x4000, ttl, proto, 0, ip4(src), ip4(dst))
    h = h[:10] + struct.pack("!H", csum(h)) + h[12:]
    return h + payload
def tcp(src, dst, sp, dp, seq, ack, flags, data=b""):
    h = struct.pack("!HHIIBBHHH", sp, dp, seq, ack, 5 << 4, flags, 64240, 0, 0)
    pseudo = ip4(src) + ip4(dst) + struct.pack("!BBH", 0, 6, len(h) + len(data))
    c = csum(pseudo + h + data)
    return h[:16] + struct.pack("!H", c) + h[18:] + data
def udp(src, dst, sp, dp, data):
    h = struct.pack("!HHHH", sp, dp, 8 + len(data), 0)
    pseudo = ip4(src) + ip4(dst) + struct.pack("!BBH", 0, 17, 8 + len(data))
    return h[:6] + struct.pack("!H", csum(pseudo + h + data) or 0xFFFF) + data
def icmp_echo(seq):
    h = struct.pack("!BBHHH", 8, 0, 0, 0x1234, seq) + b"abcdefghijklmnop"
    return h[:2] + struct.pack("!H", csum(h)) + h[4:]

pk = []
pk.append(eth("ff:ff:ff:ff:ff:ff", A_MAC, 0x0806, struct.pack("!HHBBH", 1, 0x0800, 6, 4, 1) + mac(A_MAC) + ip4(A_IP) + b"\0" * 6 + ip4(B_IP)))
pk.append(eth(B_MAC, A_MAC, 0x0800, ipv4(A_IP, B_IP, 1, icmp_echo(1), 0x0101)))
pk.append(eth(B_MAC, A_MAC, 0x0800, ipv4(A_IP, B_IP, 6, tcp(A_IP, B_IP, 50000, 5000, 1000, 0, 0x02), 0x0102)))
pk.append(eth(A_MAC, B_MAC, 0x0800, ipv4(B_IP, A_IP, 6, tcp(B_IP, A_IP, 5000, 50000, 7000, 1001, 0x12), 0x0201)))
pk.append(eth(B_MAC, A_MAC, 0x0800, ipv4(A_IP, B_IP, 6, tcp(A_IP, B_IP, 50000, 5000, 1001, 7001, 0x18, b"Hello server"), 0x0103)))
pk.append(eth(B_MAC, A_MAC, 0x0800, ipv4(A_IP, B_IP, 17, udp(A_IP, B_IP, 51000, 5000, b"Hello over UDP"), 0x0104)))

with open("sample_capture.pcap", "wb") as f:
    f.write(struct.pack("<IHHiIII", 0xA1B2C3D4, 2, 4, 0, 0, 65535, 1))
    for i, p in enumerate(pk):
        f.write(struct.pack("<IIII", 1700000000 + i, 0, len(p), len(p)) + p)

def block(t, body):
    pad = (-len(body)) % 4
    n = 12 + len(body) + pad
    return struct.pack("<II", t, n) + body + b"\0" * pad + struct.pack("<I", n)
with open("sample_capture.pcapng", "wb") as f:
    f.write(block(0x0A0D0D0A, struct.pack("<IHHq", 0x1A2B3C4D, 1, 0, -1)))
    f.write(block(1, struct.pack("<HHI", 1, 0, 65535)))
    for i, p in enumerate(pk):
        f.write(block(6, struct.pack("<IIIII", 0, 0, i, len(p), len(p)) + p))
print("wrote sample_capture.pcap and sample_capture.pcapng with", len(pk), "packets")
