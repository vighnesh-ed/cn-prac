import java.io.*;
import java.nio.file.*;
import java.util.*;

// Packet-format analyzer: reads a Wireshark capture (.pcap OR .pcapng) and prints every header field of
// Ethernet II, IPv4, TCP, UDP (plus ICMP and ARP) for each packet.  Same output as packet_analyzer.py / packet_analyzer.cpp.
//   java PacketAnalyzer capture.pcap            analyze all packets
//   java PacketAnalyzer capture.pcap -n 3       only the first 3 packets
//   java PacketAnalyzer --hex "ffffffffffff..." analyze one packet given as a hex string
public class PacketAnalyzer {
    static final String USAGE =
        "Packet-format analyzer: reads a Wireshark capture (.pcap OR .pcapng) and prints every header field of\n" +
        "Ethernet II, IPv4, TCP, UDP (plus ICMP and ARP) for each packet.\n\n" +
        "Usage:   packet_analyzer capture.pcap            analyze all packets\n" +
        "         packet_analyzer capture.pcap -n 3       only the first 3 packets\n" +
        "         packet_analyzer --hex \"ffffffffffff...\" analyze one packet given as a hex string\n" +
        "(Save in Wireshark: File > Save As > any name. Both Wireshark formats are understood.)\n";

    // ---- byte readers
    static long rd(byte[] d, int p, int n, boolean le) {
        long v = 0;
        for (int i = 0; i < n; i++) { int b = p + i < d.length ? d[p + i] & 0xFF : 0; v = le ? v | ((long) b << (8 * i)) : (v << 8) | b; }
        return v;
    }
    static long be16(byte[] d, int p) { return rd(d, p, 2, false); }
    static long be32(byte[] d, int p) { return rd(d, p, 4, false); }
    static String hex(long v, int w) { return String.format("%0" + w + "x", v); }
    static String mac(byte[] d, int p) { StringBuilder s = new StringBuilder(); for (int i = 0; i < 6; i++) { if (i > 0) s.append(":"); s.append(hex(d[p + i] & 0xFF, 2)); } return s.toString(); }
    static String ipstr(byte[] d, int p) { StringBuilder s = new StringBuilder(); for (int i = 0; i < 4; i++) { if (i > 0) s.append("."); s.append(d[p + i] & 0xFF); } return s.toString(); }
    static String bin(int v, int w) { StringBuilder s = new StringBuilder(); for (int i = w - 1; i >= 0; i--) s.append(((v >> i) & 1) == 1 ? '1' : '0'); return s.toString(); }
    static byte[] slice(byte[] d, int a, int b) {
        a = Math.min(Math.max(a, 0), d.length); b = Math.min(Math.max(b, a), d.length);
        return Arrays.copyOfRange(d, a, b);
    }
    static byte[] slice(byte[] d, int a) { return slice(d, a, d.length); }

    // ---- readers
    static long linktype = 1;
    static List<byte[]> readPcap(byte[] d) {
        long m = rd(d, 0, 4, true); boolean le;
        if (m == 0xA1B2C3D4L || m == 0xA1B23C4DL) le = true;                // bytes d4 c3 b2 a1 / 4d 3c b2 a1
        else if (m == 0xD4C3B2A1L || m == 0x4D3CB2A1L) le = false;
        else { System.err.println("not a pcap file"); System.exit(1); return null; }
        linktype = rd(d, 20, 4, le);
        List<byte[]> pkts = new ArrayList<>(); int pos = 24;
        while (pos + 16 <= d.length) {
            int caplen = (int) rd(d, pos + 8, 4, le);
            pkts.add(slice(d, pos + 16, pos + 16 + caplen));
            pos += 16 + caplen;
        }
        return pkts;
    }
    static List<byte[]> readPcapng(byte[] d) {
        List<byte[]> pkts = new ArrayList<>(); boolean le = true; int pos = 0;
        while (pos + 12 <= d.length) {
            long btype = rd(d, pos, 4, le), blen = rd(d, pos + 4, 4, le);
            if (btype == 0x0A0D0D0AL) {                                       // section header: detect byte order
                le = !((d[pos + 8] & 0xFF) == 0x1a && (d[pos + 9] & 0xFF) == 0x2b && (d[pos + 10] & 0xFF) == 0x3c && (d[pos + 11] & 0xFF) == 0x4d);
                btype = rd(d, pos, 4, le); blen = rd(d, pos + 4, 4, le);
            }
            byte[] body = slice(d, pos + 8, (int) (pos + blen - 4));
            if (btype == 1) linktype = rd(body, 0, 2, le);                    // interface description block
            else if (btype == 6) {                                            // enhanced packet block
                int cap = (int) rd(body, 12, 4, le);
                pkts.add(slice(body, 20, 20 + cap));
            }
            if (blen == 0) break;
            pos += blen;
        }
        return pkts;
    }
    static List<byte[]> readCapture(String path) throws IOException {
        byte[] d = Files.readAllBytes(Paths.get(path));
        boolean ng = d.length >= 4 && (d[0] & 0xFF) == 0x0a && (d[1] & 0xFF) == 0x0d && (d[2] & 0xFF) == 0x0d && (d[3] & 0xFF) == 0x0a;
        return ng ? readPcapng(d) : readPcap(d);
    }

    // ---- decoders
    static void show(String title, String... kv) {
        System.out.println("  [" + title + "]");
        for (int i = 0; i < kv.length; i += 2) System.out.println("    " + String.format("%-22s", kv[i]) + kv[i + 1]);
    }
    static String etypeName(long e) { return e == 0x0800 ? "IPv4" : e == 0x0806 ? "ARP" : e == 0x86DD ? "IPv6" : "other"; }
    static String protoName(int p) { return p == 1 ? "ICMP" : p == 6 ? "TCP" : p == 17 ? "UDP" : p == 89 ? "OSPF" : "other"; }
    static String tcpFlags(int f) {
        String[] n = {"CWR", "ECE", "URG", "ACK", "PSH", "RST", "SYN", "FIN"}; int[] m = {0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01};
        StringBuilder s = new StringBuilder();
        for (int i = 0; i < 8; i++) if ((f & m[i]) != 0) { if (s.length() > 0) s.append(","); s.append(n[i]); }
        return s.length() == 0 ? "none" : s.toString();
    }
    static void analyze(byte[] pkt, int no) {
        System.out.println("=".repeat(74));
        System.out.println("Packet " + no + "   (" + pkt.length + " bytes on the wire)");
        if (pkt.length < 14) { System.out.println("  too short"); return; }
        long et = be16(pkt, 12);
        show("Ethernet II  - 14 bytes", "Destination MAC", mac(pkt, 0), "Source MAC", mac(pkt, 6), "EtherType", "0x" + hex(et, 4) + " (" + etypeName(et) + ")");
        byte[] p = slice(pkt, 14);
        if (et == 0x0806 && p.length >= 28) {
            long op = be16(p, 6);
            show("ARP - 28 bytes", "Operation", op + " (" + (op == 1 ? "request" : op == 2 ? "reply" : "?") + ")",
                 "Sender MAC / IP", mac(p, 8) + " / " + ipstr(p, 14), "Target MAC / IP", mac(p, 18) + " / " + ipstr(p, 24));
            return;
        }
        if (et != 0x0800 || p.length < 20) { System.out.println("  (not IPv4 - stopping)"); return; }

        int vihl = p[0] & 0xFF, tos = p[1] & 0xFF, ttl = p[8] & 0xFF, proto = p[9] & 0xFF;
        long tlen = be16(p, 2), ident = be16(p, 4), ff = be16(p, 6), csum = be16(p, 10);
        int ihl = (vihl & 0x0F) * 4, flags = (int) (ff >> 13);
        show("IPv4 - " + ihl + " bytes", "Version", "" + (vihl >> 4), "Header length", ihl + " bytes (IHL=" + (vihl & 0xF) + ")",
             "DSCP/ToS", "0x" + hex(tos, 2), "Total length", "" + tlen, "Identification", "0x" + hex(ident, 4) + " (" + ident + ")",
             "Flags", "0b" + bin(flags, 3) + "  (DF=" + ((flags >> 1) & 1) + ", MF=" + (flags & 1) + ")",
             "Fragment offset", "" + (ff & 0x1FFF), "TTL", "" + ttl, "Protocol", proto + " (" + protoName(proto) + ")",
             "Header checksum", "0x" + hex(csum, 4), "Source IP", ipstr(p, 12), "Destination IP", ipstr(p, 16));
        byte[] t = slice(p, ihl), payload;
        if (proto == 6 && t.length >= 20) {
            long sp = be16(t, 0), dp = be16(t, 2), seq = be32(t, 4), ack = be32(t, 8), win = be16(t, 14), cs = be16(t, 16), urg = be16(t, 18);
            int off = t[12] & 0xFF, fl = t[13] & 0xFF, hl = (off >> 4) * 4;
            show("TCP - " + hl + " bytes", "Source port", "" + sp, "Destination port", "" + dp, "Sequence number", "" + seq,
                 "Acknowledgment no.", "" + ack, "Header length", hl + " bytes", "Flags", "0x" + hex(fl, 2) + "  [" + tcpFlags(fl) + "]",
                 "Window size", "" + win, "Checksum", "0x" + hex(cs, 4), "Urgent pointer", "" + urg);
            payload = slice(t, hl);
        } else if (proto == 17 && t.length >= 8) {
            long sp = be16(t, 0), dp = be16(t, 2), ln = be16(t, 4), cs = be16(t, 6);
            show("UDP - 8 bytes", "Source port", "" + sp, "Destination port", "" + dp, "Length", ln + " (8 header + " + (ln - 8) + " data)", "Checksum", "0x" + hex(cs, 4));
            payload = slice(t, 8);
        } else if (proto == 1 && t.length >= 8) {
            int ty = t[0] & 0xFF, code = t[1] & 0xFF; long cs = be16(t, 2);
            show("ICMP - 8 bytes", "Type", ty + " (" + (ty == 8 ? "echo request" : ty == 0 ? "echo reply" : "other") + ")", "Code", "" + code, "Checksum", "0x" + hex(cs, 4));
            payload = slice(t, 8);
        } else payload = t;
        if (payload.length > 0) {
            StringBuilder txt = new StringBuilder();
            for (int i = 0; i < payload.length && i < 48; i++) { int b = payload[i] & 0xFF; txt.append(b >= 32 && b < 127 ? (char) b : '.'); }
            System.out.println("  [Payload - " + payload.length + " bytes]  " + txt);
        }
    }
    public static void main(String[] a) throws Exception {
        if (a.length == 0) { System.out.print(USAGE); return; }
        if (a[0].equals("--hex")) {
            String h = (a.length > 1 ? a[1] : "").replace(" ", "").replace(":", "");
            byte[] b = new byte[h.length() / 2];
            for (int i = 0; i < b.length; i++) b[i] = (byte) Integer.parseInt(h.substring(2 * i, 2 * i + 2), 16);
            analyze(b, 1); return;
        }
        int limit = -1;
        for (int i = 1; i + 1 < a.length; i++) if (a[i].equals("-n")) limit = Integer.parseInt(a[i + 1]);
        List<byte[]> pkts = readCapture(a[0]);
        if (linktype != 1) System.out.println("Warning: link type " + linktype + " is not Ethernet; results may be wrong.");
        System.out.println(a[0] + ": " + pkts.size() + " packets");
        for (int i = 0; i < pkts.size() && (limit < 0 || i < limit); i++) analyze(pkts.get(i), i + 1);
    }
}
