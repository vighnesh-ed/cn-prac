// Packet-format analyzer: reads a Wireshark capture (.pcap OR .pcapng) and prints every header field of
// Ethernet II, IPv4, TCP, UDP (plus ICMP and ARP) for each packet.  Same output as packet_analyzer.py / PacketAnalyzer.java.
//   ./packet_analyzer capture.pcap            analyze all packets
//   ./packet_analyzer capture.pcap -n 3       only the first 3 packets
//   ./packet_analyzer --hex "ffffffffffff..." analyze one packet given as a hex string
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
using namespace std;
typedef vector<uint8_t> Bytes;

static const char* USAGE =
"Packet-format analyzer: reads a Wireshark capture (.pcap OR .pcapng) and prints every header field of\n"
"Ethernet II, IPv4, TCP, UDP (plus ICMP and ARP) for each packet.\n\n"
"Usage:   packet_analyzer capture.pcap            analyze all packets\n"
"         packet_analyzer capture.pcap -n 3       only the first 3 packets\n"
"         packet_analyzer --hex \"ffffffffffff...\" analyze one packet given as a hex string\n"
"(Save in Wireshark: File > Save As > any name. Both Wireshark formats are understood.)\n";

// ---- byte readers
static uint64_t rd(const Bytes& d, size_t p, int n, bool le) {
    uint64_t v = 0;
    for (int i = 0; i < n; i++) { uint8_t b = p + i < d.size() ? d[p + i] : 0; v = le ? v | ((uint64_t)b << (8 * i)) : (v << 8) | b; }
    return v;
}
static uint32_t be16(const Bytes& d, size_t p) { return (uint32_t)rd(d, p, 2, false); }
static uint32_t be32(const Bytes& d, size_t p) { return (uint32_t)rd(d, p, 4, false); }

static string hex(uint64_t v, int w) { char b[32]; snprintf(b, sizeof b, "%0*llx", w, (unsigned long long)v); return b; }
static string mac(const Bytes& d, size_t p) { string s; for (int i = 0; i < 6; i++) { if (i) s += ":"; s += hex(d[p + i], 2); } return s; }
static string ipstr(const Bytes& d, size_t p) { string s; for (int i = 0; i < 4; i++) { if (i) s += "."; s += to_string(d[p + i]); } return s; }
static string bin(uint32_t v, int w) { string s; for (int i = w - 1; i >= 0; i--) s += ((v >> i) & 1) ? '1' : '0'; return s; }
static Bytes slice(const Bytes& d, size_t a, size_t b = (size_t)-1) {
    if (a > d.size()) a = d.size();
    if (b > d.size()) b = d.size();
    if (b < a) b = a;
    return Bytes(d.begin() + a, d.begin() + b);
}

// ---- readers
struct Capture { uint32_t linktype = 1; vector<Bytes> pkts; };
static Capture read_pcap(const Bytes& d) {
    Capture c; bool le;
    uint32_t m = (uint32_t)rd(d, 0, 4, true);
    if (m == 0xA1B2C3D4 || m == 0xA1B23C4D) le = true;                    // bytes d4 c3 b2 a1  /  4d 3c b2 a1
    else if (m == 0xD4C3B2A1 || m == 0x4D3CB2A1) le = false;
    else { cerr << "not a pcap file" << endl; exit(1); }
    c.linktype = (uint32_t)rd(d, 20, 4, le);
    size_t pos = 24;
    while (pos + 16 <= d.size()) {
        uint32_t caplen = (uint32_t)rd(d, pos + 8, 4, le);
        c.pkts.push_back(slice(d, pos + 16, pos + 16 + caplen));
        pos += 16 + caplen;
    }
    return c;
}
static Capture read_pcapng(const Bytes& d) {
    Capture c; bool le = true; size_t pos = 0;
    while (pos + 12 <= d.size()) {
        uint32_t btype = (uint32_t)rd(d, pos, 4, le), blen = (uint32_t)rd(d, pos + 4, 4, le);
        if (btype == 0x0A0D0D0A) {                                         // section header: detect byte order
            le = !(d[pos + 8] == 0x1a && d[pos + 9] == 0x2b && d[pos + 10] == 0x3c && d[pos + 11] == 0x4d);
            btype = (uint32_t)rd(d, pos, 4, le); blen = (uint32_t)rd(d, pos + 4, 4, le);
        }
        Bytes body = slice(d, pos + 8, pos + blen - 4);
        if (btype == 1) c.linktype = (uint32_t)rd(body, 0, 2, le);        // interface description block
        else if (btype == 6) {                                             // enhanced packet block
            uint32_t cap = (uint32_t)rd(body, 12, 4, le);
            c.pkts.push_back(slice(body, 20, 20 + cap));
        }
        if (blen == 0) break;
        pos += blen;
    }
    return c;
}
static Capture read_capture(const string& path) {
    ifstream f(path, ios::binary); if (!f) { cerr << "cannot open " << path << endl; exit(1); }
    Bytes d((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    return (d.size() >= 4 && d[0] == 0x0a && d[1] == 0x0d && d[2] == 0x0d && d[3] == 0x0a) ? read_pcapng(d) : read_pcap(d);
}

// ---- decoders
typedef vector<pair<string, string>> Rows;
static void show(const string& title, const Rows& rows) {
    cout << "  [" << title << "]" << endl;
    for (auto& r : rows) { cout << "    " << left << setw(22) << r.first << right << r.second << endl; }
}
static string etype_name(uint32_t e) { return e == 0x0800 ? "IPv4" : e == 0x0806 ? "ARP" : e == 0x86DD ? "IPv6" : "other"; }
static string proto_name(int p) { return p == 1 ? "ICMP" : p == 6 ? "TCP" : p == 17 ? "UDP" : p == 89 ? "OSPF" : "other"; }
static string tcp_flags(int f) {
    static const pair<const char*, int> names[] = {{"CWR", 0x80}, {"ECE", 0x40}, {"URG", 0x20}, {"ACK", 0x10}, {"PSH", 0x08}, {"RST", 0x04}, {"SYN", 0x02}, {"FIN", 0x01}};
    string s; for (auto& n : names) if (f & n.second) { if (!s.empty()) s += ","; s += n.first; }
    return s.empty() ? "none" : s;
}
static void analyze(const Bytes& pkt, int no = 1) {
    cout << string(74, '=') << endl;
    cout << "Packet " << no << "   (" << pkt.size() << " bytes on the wire)" << endl;
    if (pkt.size() < 14) { cout << "  too short" << endl; return; }
    uint32_t et = be16(pkt, 12);
    show("Ethernet II  - 14 bytes", {{"Destination MAC", mac(pkt, 0)}, {"Source MAC", mac(pkt, 6)},
                                      {"EtherType", "0x" + hex(et, 4) + " (" + etype_name(et) + ")"}});
    Bytes p = slice(pkt, 14);
    if (et == 0x0806 && p.size() >= 28) {
        uint32_t op = be16(p, 6);
        show("ARP - 28 bytes", {{"Operation", to_string(op) + " (" + (op == 1 ? "request" : op == 2 ? "reply" : "?") + ")"},
                                 {"Sender MAC / IP", mac(p, 8) + " / " + ipstr(p, 14)}, {"Target MAC / IP", mac(p, 18) + " / " + ipstr(p, 24)}});
        return;
    }
    if (et != 0x0800 || p.size() < 20) { cout << "  (not IPv4 - stopping)" << endl; return; }

    int vihl = p[0], tos = p[1], ttl = p[8], proto = p[9];
    uint32_t tlen = be16(p, 2), ident = be16(p, 4), ff = be16(p, 6), csum = be16(p, 10);
    int ihl = (vihl & 0x0F) * 4, flags = ff >> 13;
    show("IPv4 - " + to_string(ihl) + " bytes", {{"Version", to_string(vihl >> 4)}, {"Header length", to_string(ihl) + " bytes (IHL=" + to_string(vihl & 0xF) + ")"},
         {"DSCP/ToS", "0x" + hex(tos, 2)}, {"Total length", to_string(tlen)}, {"Identification", "0x" + hex(ident, 4) + " (" + to_string(ident) + ")"},
         {"Flags", "0b" + bin(flags, 3) + "  (DF=" + to_string((flags >> 1) & 1) + ", MF=" + to_string(flags & 1) + ")"},
         {"Fragment offset", to_string(ff & 0x1FFF)}, {"TTL", to_string(ttl)}, {"Protocol", to_string(proto) + " (" + proto_name(proto) + ")"},
         {"Header checksum", "0x" + hex(csum, 4)}, {"Source IP", ipstr(p, 12)}, {"Destination IP", ipstr(p, 16)}});
    Bytes t = slice(p, ihl), payload;
    if (proto == 6 && t.size() >= 20) {
        uint32_t sp = be16(t, 0), dp = be16(t, 2), seq = be32(t, 4), ack = be32(t, 8), win = be16(t, 14), cs = be16(t, 16), urg = be16(t, 18);
        int off = t[12], fl = t[13], hl = (off >> 4) * 4;
        show("TCP - " + to_string(hl) + " bytes", {{"Source port", to_string(sp)}, {"Destination port", to_string(dp)}, {"Sequence number", to_string(seq)},
             {"Acknowledgment no.", to_string(ack)}, {"Header length", to_string(hl) + " bytes"}, {"Flags", "0x" + hex(fl, 2) + "  [" + tcp_flags(fl) + "]"},
             {"Window size", to_string(win)}, {"Checksum", "0x" + hex(cs, 4)}, {"Urgent pointer", to_string(urg)}});
        payload = slice(t, hl);
    } else if (proto == 17 && t.size() >= 8) {
        uint32_t sp = be16(t, 0), dp = be16(t, 2), ln = be16(t, 4), cs = be16(t, 6);
        show("UDP - 8 bytes", {{"Source port", to_string(sp)}, {"Destination port", to_string(dp)},
             {"Length", to_string(ln) + " (8 header + " + to_string((int)ln - 8) + " data)"}, {"Checksum", "0x" + hex(cs, 4)}});
        payload = slice(t, 8);
    } else if (proto == 1 && t.size() >= 8) {
        int ty = t[0], code = t[1]; uint32_t cs = be16(t, 2);
        show("ICMP - 8 bytes", {{"Type", to_string(ty) + " (" + (ty == 8 ? "echo request" : ty == 0 ? "echo reply" : "other") + ")"},
             {"Code", to_string(code)}, {"Checksum", "0x" + hex(cs, 4)}});
        payload = slice(t, 8);
    } else payload = t;
    if (!payload.empty()) {
        string txt; for (size_t i = 0; i < payload.size() && i < 48; i++) txt += (payload[i] >= 32 && payload[i] < 127) ? (char)payload[i] : '.';
        cout << "  [Payload - " << payload.size() << " bytes]  " << txt << endl;
    }
}
int main(int argc, char** argv) {
    if (argc < 2) { cout << USAGE; return 0; }
    string a1 = argv[1];
    if (a1 == "--hex") {
        string h = argc > 2 ? argv[2] : "", clean; for (char c : h) if (c != ' ' && c != ':') clean += c;
        Bytes b; for (size_t i = 0; i + 1 < clean.size(); i += 2) b.push_back((uint8_t)strtol(clean.substr(i, 2).c_str(), nullptr, 16));
        analyze(b); return 0;
    }
    int limit = -1;
    for (int i = 2; i + 1 < argc; i++) if (string(argv[i]) == "-n") limit = atoi(argv[i + 1]);
    Capture c = read_capture(a1);
    if (c.linktype != 1) cout << "Warning: link type " << c.linktype << " is not Ethernet; results may be wrong." << endl;
    cout << a1 << ": " << c.pkts.size() << " packets" << endl;
    for (size_t i = 0; i < c.pkts.size() && (limit < 0 || (int)i < limit); i++) analyze(c.pkts[i], (int)i + 1);
}
