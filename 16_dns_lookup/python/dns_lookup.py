"""DNS lookup in Python (same menu and same output as DNSLookup.java / dns_lookup.cpp)
   python3 dns_lookup.py                (menu: 1 URL -> IP, 2 IP -> URL, 0 exit)
   python3 dns_lookup.py google.com     or     python3 dns_lookup.py 8.8.8.8     (auto-detects the direction)"""
import re, socket, sys

def clean(s):                                       # accept "https://www.google.com/path" too
    s = re.sub(r"^[a-zA-Z]+://", "", s)
    return re.sub(r"[/:].*$", "", s)

def url_to_ip(url):
    host = clean(url)
    try:
        infos = socket.getaddrinfo(host, None, type=socket.SOCK_STREAM)     # sends the DNS query (A / AAAA records)
    except socket.gaierror:
        print(f"Could not resolve '{host}' (no such host / no DNS access)."); return
    print(f"Host {host} resolves to:")
    seen = []
    for fam, _, _, _, sa in infos:
        if sa[0] not in seen:
            seen.append(sa[0])
            print(f"   {sa[0]}" + ("  (IPv6)" if fam == socket.AF_INET6 else "  (IPv4)"))

def ip_to_url(ip):
    for fam in (socket.AF_INET, socket.AF_INET6):
        try: socket.inet_pton(fam, ip); break
        except OSError: pass
    else:
        print(f"'{ip}' is not a valid IP address."); return
    try:
        name = socket.gethostbyaddr(ip)[0]                                  # reverse (PTR) lookup
        print(f"IP {ip} -> {name}")
    except (socket.herror, socket.gaierror):
        print(f"No reverse DNS (PTR) record for {ip}")

def lookup(s):
    (ip_to_url if re.fullmatch(r"[0-9.]+", s) or (":" in s and re.fullmatch(r"[0-9a-fA-F:.]+", s)) else url_to_ip)(s)   # IPv4 / IPv6 literal, else a URL

if len(sys.argv) > 1:
    lookup(sys.argv[1])
else:
    while True:
        try: c = input("\n1) URL -> IP   2) IP -> URL   0) Exit : ").strip()
        except EOFError: break
        if c == "0": break
        if c == "1": url_to_ip(input("Enter URL / hostname: ").strip())
        elif c == "2": ip_to_url(input("Enter IP address: ").strip())
        else: print("Invalid choice.")
