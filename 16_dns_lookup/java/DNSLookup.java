import java.net.*;
import java.util.Scanner;

// DNS lookup program (Java):  1) URL -> IP address(es)    2) IP address -> URL (reverse lookup)
// Usage: java DNSLookup                (menu)      or      java DNSLookup <hostname-or-ip>   (auto-detects)
public class DNSLookup {
    public static void main(String[] args) throws Exception {
        if (args.length > 0) { lookup(args[0]); return; }
        Scanner sc = new Scanner(System.in);
        while (true) {
            System.out.print("\n1) URL -> IP   2) IP -> URL   0) Exit : ");
            if (!sc.hasNextLine()) break;
            String c = sc.nextLine().trim();
            if (c.equals("0")) break;
            if (c.equals("1")) { System.out.print("Enter URL / hostname: "); urlToIp(sc.nextLine().trim()); }
            else if (c.equals("2")) { System.out.print("Enter IP address: "); ipToUrl(sc.nextLine().trim()); }
            else System.out.println("Invalid choice.");
        }
    }

    static void lookup(String s) {
        if (s.matches("[0-9.]+") || (s.contains(":") && s.matches("[0-9a-fA-F:.]+"))) ipToUrl(s); else urlToIp(s);   // IPv4 / IPv6 literal, else a URL
    }

    static String clean(String s) {                              // accept "https://www.google.com/path" too
        return s.replaceFirst("^[a-zA-Z]+://", "").replaceFirst("[/:].*$", "");
    }

    static void urlToIp(String url) {
        String host = clean(url);
        try {
            InetAddress[] all = InetAddress.getAllByName(host);   // sends the DNS query (A / AAAA records)
            System.out.println("Host " + host + " resolves to:");
            for (InetAddress a : all) System.out.println("   " + a.getHostAddress() + (a instanceof Inet6Address ? "  (IPv6)" : "  (IPv4)"));
        } catch (UnknownHostException e) {
            System.out.println("Could not resolve '" + host + "' (no such host / no DNS access).");
        }
    }

    static void ipToUrl(String ip) {
        try {
            InetAddress a = InetAddress.getByName(ip);            // an IP literal: no DNS query yet
            String name = a.getCanonicalHostName();               // reverse (PTR) lookup
            if (name.equals(a.getHostAddress())) System.out.println("No reverse DNS (PTR) record for " + ip);
            else System.out.println("IP " + ip + " -> " + name);
        } catch (UnknownHostException e) {
            System.out.println("'" + ip + "' is not a valid IP address.");
        }
    }
}
