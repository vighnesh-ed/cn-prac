"""
Packet-format analyzer: reads a Wireshark capture (.pcap OR .pcapng) and prints every header field of
Ethernet II, IPv4, TCP, UDP (plus ICMP and ARP) for each packet.

Usage:   python packet_analyzer.py capture.pcap            analyze all packets
         python packet_analyzer.py capture.pcap -n 3       only the first 3 packets
         python packet_analyzer.py --hex "ffffffffffff..." analyze one packet given as a hex string
(Save in Wireshark: File > Save As > any name. Both Wireshark formats are understood.)
"""
import struct, sys

def mac(b):  return ":".join(f"{x:02x}" for x in b)
def ip(b):   return ".".join(str(x) for x in b)

# ---------------------------------------------------------------- readers
def read_pcap(data):
    magic = data[:4]
    if magic in (b"\xd4\xc3\xb2\xa1", b"\x4d\x3c\xb2\xa1"): e = "<"
    elif magic in (b"\xa1\xb2\xc3\xd4", b"\xa1\xb2\x3c\x4d"): e = ">"
    else: raise ValueError("not a pcap file")
    linktype = struct.unpack(e + "I", data[20:24])[0]
    pos, pkts = 24, []
    while pos + 16 <= len(data):
        sec, usec, caplen, origlen = struct.unpack(e + "IIII", data[pos:pos + 16])
        pkts.append((sec + usec / 1e6, data[pos + 16: pos + 16 + caplen]))
        pos += 16 + caplen
    return linktype, pkts

def read_pcapng(data):
    pos, pkts, linktype, e = 0, [], 1, "<"
    while pos + 12 <= len(data):
        btype, blen = struct.unpack(e + "II", data[pos:pos + 8])
        if btype == 0x0A0D0D0A:                                   # section header: detect byte order
            e = "<" if data[pos + 8:pos + 12] == b"\x4d\x3c\x2b\x1a" else ">"
            btype, blen = struct.unpack(e + "II", data[pos:pos + 8])
        body = data[pos + 8: pos + blen - 4]
        if btype == 1:                                            # interface description block
            linktype = struct.unpack(e + "H", body[:2])[0]
        elif btype == 6:                                          # enhanced packet block
            _, th, tl, cap, orig = struct.unpack(e + "IIIII", body[:20])
            pkts.append((((th << 32) | tl) / 1e6, body[20:20 + cap]))
        pos += blen
    return linktype, pkts

def read_capture(path):
    data = open(path, "rb").read()
    return read_pcapng(data) if data[:4] == b"\x0a\x0d\x0d\x0a" else read_pcap(data)

# ---------------------------------------------------------------- decoders
def show(title, rows):
    print(f"  [{title}]")
    for k, v in rows: print(f"    {k:<22}{v}")

ETYPES = {0x0800: "IPv4", 0x0806: "ARP", 0x86DD: "IPv6"}
PROTOS = {1: "ICMP", 6: "TCP", 17: "UDP", 89: "OSPF"}

def tcp_flags(f):
    names = [("CWR", 0x80), ("ECE", 0x40), ("URG", 0x20), ("ACK", 0x10), ("PSH", 0x08), ("RST", 0x04), ("SYN", 0x02), ("FIN", 0x01)]
    return ",".join(n for n, m in names if f & m) or "none"

def analyze(pkt, no=1):
    print("=" * 74)
    print(f"Packet {no}   ({len(pkt)} bytes on the wire)")
    if len(pkt) < 14: print("  too short"); return
    dst, src, et = pkt[0:6], pkt[6:12], struct.unpack("!H", pkt[12:14])[0]
    show("Ethernet II  - 14 bytes", [("Destination MAC", mac(dst)), ("Source MAC", mac(src)),
                                      ("EtherType", f"0x{et:04x} ({ETYPES.get(et, 'other')})")])
    p = pkt[14:]
    if et == 0x0806 and len(p) >= 28:
        op = struct.unpack("!H", p[6:8])[0]
        show("ARP - 28 bytes", [("Operation", f"{op} ({'request' if op == 1 else 'reply' if op == 2 else '?'})"),
                                 ("Sender MAC / IP", f"{mac(p[8:14])} / {ip(p[14:18])}"),
                                 ("Target MAC / IP", f"{mac(p[18:24])} / {ip(p[24:28])}")])
        return
    if et != 0x0800 or len(p) < 20: print("  (not IPv4 - stopping)"); return

    vihl, tos, tlen, ident, ff, ttl, proto, csum = struct.unpack("!BBHHHBBH", p[:12])
    ihl = (vihl & 0x0F) * 4
    flags = ff >> 13
    show(f"IPv4 - {ihl} bytes", [("Version", vihl >> 4), ("Header length", f"{ihl} bytes (IHL={vihl & 0xF})"),
         ("DSCP/ToS", f"0x{tos:02x}"), ("Total length", tlen), ("Identification", f"0x{ident:04x} ({ident})"),
         ("Flags", f"0b{flags:03b}  (DF={(flags >> 1) & 1}, MF={flags & 1})"), ("Fragment offset", ff & 0x1FFF),
         ("TTL", ttl), ("Protocol", f"{proto} ({PROTOS.get(proto, 'other')})"), ("Header checksum", f"0x{csum:04x}"),
         ("Source IP", ip(p[12:16])), ("Destination IP", ip(p[16:20]))])
    t = p[ihl:]
    if proto == 6 and len(t) >= 20:
        sp, dp, seq, ack, off, fl, win, cs, urg = struct.unpack("!HHIIBBHHH", t[:20])
        hl = (off >> 4) * 4
        show(f"TCP - {hl} bytes", [("Source port", sp), ("Destination port", dp), ("Sequence number", seq),
             ("Acknowledgment no.", ack), ("Header length", f"{hl} bytes"), ("Flags", f"0x{fl:02x}  [{tcp_flags(fl)}]"),
             ("Window size", win), ("Checksum", f"0x{cs:04x}"), ("Urgent pointer", urg)])
        payload = t[hl:]
    elif proto == 17 and len(t) >= 8:
        sp, dp, ln, cs = struct.unpack("!HHHH", t[:8])
        show("UDP - 8 bytes", [("Source port", sp), ("Destination port", dp), ("Length", f"{ln} (8 header + {ln - 8} data)"),
                                ("Checksum", f"0x{cs:04x}")])
        payload = t[8:]
    elif proto == 1 and len(t) >= 8:
        ty, code, cs = struct.unpack("!BBH", t[:4])
        show("ICMP - 8 bytes", [("Type", f"{ty} ({'echo request' if ty == 8 else 'echo reply' if ty == 0 else 'other'})"),
                                 ("Code", code), ("Checksum", f"0x{cs:04x}")])
        payload = t[8:]
    else:
        payload = t
    if payload:
        txt = "".join(chr(b) if 32 <= b < 127 else "." for b in payload[:48])
        print(f"  [Payload - {len(payload)} bytes]  {txt}")

def main():
    a = sys.argv[1:]
    if not a: print(__doc__); return
    if a[0] == "--hex":
        analyze(bytes.fromhex(a[1].replace(" ", "").replace(":", ""))); return
    limit = int(a[a.index("-n") + 1]) if "-n" in a else None
    linktype, pkts = read_capture(a[0])
    if linktype != 1: print(f"Warning: link type {linktype} is not Ethernet; results may be wrong.")
    print(f"{a[0]}: {len(pkts)} packets")
    for i, (ts, pkt) in enumerate(pkts[:limit], 1): analyze(pkt, i)

if __name__ == "__main__":
    main()
