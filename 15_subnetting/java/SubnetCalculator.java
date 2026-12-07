import java.util.*;

// Subnet calculator (plain bit arithmetic - every step can be explained in the exam).
//   java SubnetCalculator info  192.168.10.77/26
//   java SubnetCalculator split 192.168.10.0/24 4            (4 equal subnets, FLSM)
//   java SubnetCalculator vlsm  192.168.1.0/24 100 50 25 2   (subnets sized by host requirement, VLSM)
//   java SubnetCalculator                                    (interactive menu)
public class SubnetCalculator {
    static long ip; static int p;           // result of parse()

    static long toInt(String s) { String[] o = s.split("\\."); return (Long.parseLong(o[0]) << 24) | (Long.parseLong(o[1]) << 16) | (Long.parseLong(o[2]) << 8) | Long.parseLong(o[3]); }
    static String toStr(long n) { n &= 0xFFFFFFFFL; return (n >> 24) + "." + ((n >> 16) & 255) + "." + ((n >> 8) & 255) + "." + (n & 255); }
    static long maskOf(int p) { return p == 0 ? 0 : (0xFFFFFFFFL << (32 - p)) & 0xFFFFFFFFL; }
    static String bin32(long n) {
        StringBuilder sb = new StringBuilder();
        for (int sh : new int[]{24, 16, 8, 0}) { if (sb.length() > 0) sb.append('.'); for (int b = 7; b >= 0; b--) sb.append(((n >> (sh + b)) & 1) == 1 ? '1' : '0'); }
        return sb.toString();
    }
    static boolean parse(String cidr) {
        try {
            String[] t = cidr.split("/"); p = Integer.parseInt(t[1]);
            if (p < 0 || p > 32) { System.err.println("Error: prefix must be 0-32"); return false; }
            String[] o = t[0].split("\\.");
            if (o.length != 4) throw new Exception();
            for (String x : o) if (Integer.parseInt(x) < 0 || Integer.parseInt(x) > 255) { System.err.println("Error: bad octet " + x); return false; }
            ip = toInt(t[0]); return true;
        } catch (Exception e) { System.err.println("Error: use  a.b.c.d/prefix"); return false; }
    }
    static String[] describe(long net, int p) {           // network, mask, wildcard, broadcast, first, last, hosts
        long mask = maskOf(p), bc = (net | (~mask & 0xFFFFFFFFL));
        long hosts = p < 31 ? Math.max((1L << (32 - p)) - 2, 0) : (p == 31 ? 2 : 1);
        return new String[]{toStr(net), toStr(mask), toStr(~mask & 0xFFFFFFFFL), toStr(bc),
                p < 31 ? toStr(net + 1) : toStr(net), p < 31 ? toStr(bc - 1) : toStr(bc), String.valueOf(hosts)};
    }
    static String cls(long ip) { long f = ip >> 24; return f < 128 ? "A" : f < 192 ? "B" : f < 224 ? "C" : f < 240 ? "D (multicast)" : "E"; }

    static void info(String cidr) {
        if (!parse(cidr)) return;
        long mask = maskOf(p), net = ip & mask; String[] d = describe(net, p);
        System.out.println("Address        : " + toStr(ip) + "/" + p + "   (class " + cls(ip) + ")");
        System.out.println("Binary address : " + bin32(ip));
        System.out.println("Binary mask    : " + bin32(mask));
        System.out.println("Subnet mask    : " + d[1] + "      Wildcard: " + d[2]);
        System.out.println("Network address: " + d[0] + "   (IP AND mask)");
        System.out.println("Broadcast      : " + d[3]);
        System.out.println("Host range     : " + d[4] + " - " + d[5]);
        System.out.println("Usable hosts   : " + d[6] + "   (2^" + (32 - p) + " - 2)");
    }
    static void row(int i, long net, int p, String label) {
        String[] d = describe(net, p);
        System.out.println(String.format("%-3d%-10s%-19s%-17s%-33s%-16s%s", i, label, d[0] + "/" + p, d[1], d[4] + " - " + d[5], d[3], d[6]));
    }
    static void head() { System.out.println(String.format("%-3s%-10s%-19s%-17s%-33s%-16s%s", "#", "need", "Network", "Mask", "Usable range", "Broadcast", "Hosts")); }

    static void split(String cidr, int n) {
        if (!parse(cidr)) return;
        int bits = 0; while ((1 << bits) < n) bits++;                        // borrow bits: 2^bits >= n
        int newp = p + bits;
        if (newp > 30) { System.out.println("Cannot split that far."); return; }
        System.out.println("Borrow " + bits + " bit(s) -> /" + p + " becomes /" + newp + "; " + (1 << bits) + " subnets of " + ((1L << (32 - newp)) - 2) + " hosts each\n");
        head();
        long base = ip & maskOf(p);
        for (int i = 0; i < (1 << bits); i++) row(i + 1, base + (long) i * (1L << (32 - newp)), newp, "");
    }
    static void vlsm(String cidr, List<Integer> needs) {
        if (!parse(cidr)) return;
        long base = ip & maskOf(p), cur = base, end = base + (1L << (32 - p));
        head();
        needs.sort(Collections.reverseOrder());                              // biggest requirement first = no wasted space
        for (int i = 0; i < needs.size(); i++) {
            int h = needs.get(i), hb = 2; while ((1L << hb) - 2 < h) hb++;   // host bits so that 2^hb - 2 >= h
            long size = 1L << hb;
            if (cur + size > end) { System.out.println("-- not enough space for " + h + " hosts"); return; }
            row(i + 1, cur, 32 - hb, String.valueOf(h)); cur += size;
        }
        System.out.println("\nUnused space left: " + (end - cur) + " addresses");
    }
    static Scanner sc;
    static String ask(String prompt) { System.out.print(prompt); return sc.hasNextLine() ? sc.nextLine().trim() : null; }
    static void menu() {
        sc = new Scanner(System.in);
        while (true) {
            String c = ask("\n1) Subnet info  2) Split into N equal subnets  3) VLSM  0) Exit : ");
            if (c == null || c.equals("0")) break;
            if (c.equals("1")) info(ask("IP/prefix (e.g. 192.168.10.77/26): "));
            else if (c.equals("2")) { String net = ask("Network/prefix: "); int n = Integer.parseInt(ask("Number of subnets: ")); split(net, n); }
            else if (c.equals("3")) {
                String net = ask("Network/prefix: "); String h = ask("Hosts per subnet, space separated: ");
                List<Integer> v = new ArrayList<>(); for (String x : h.split("\\s+")) if (!x.isEmpty()) v.add(Integer.parseInt(x)); vlsm(net, v);
            }
        }
    }
    public static void main(String[] a) {
        if (a.length == 0) { menu(); return; }
        if (a[0].equals("info") && a.length > 1) info(a[1]);
        else if (a[0].equals("split") && a.length > 2) split(a[1], Integer.parseInt(a[2]));
        else if (a[0].equals("vlsm") && a.length > 2) { List<Integer> v = new ArrayList<>(); for (int i = 2; i < a.length; i++) v.add(Integer.parseInt(a[i])); vlsm(a[1], v); }
        else System.out.println("usage: info a.b.c.d/p | split a.b.c.d/p N | vlsm a.b.c.d/p h1 h2 ...");
    }
}
