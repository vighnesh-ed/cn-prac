// Subnet calculator (plain bit arithmetic - every step can be explained in the exam).
//   ./subnet_calculator info  192.168.10.77/26
//   ./subnet_calculator split 192.168.10.0/24 4            (4 equal subnets, FLSM)
//   ./subnet_calculator vlsm  192.168.1.0/24 100 50 25 2   (subnets sized by host requirement, VLSM)
//   ./subnet_calculator                                    (interactive menu)
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cstdio>
#include <cstdint>
using namespace std;

static uint32_t to_int(const string& s) { int a, b, c, d; char x; istringstream i(s); i >> a >> x >> b >> x >> c >> x >> d; return ((uint32_t)a << 24) | (b << 16) | (c << 8) | d; }
static string to_str(uint32_t n) { return to_string(n >> 24) + "." + to_string((n >> 16) & 255) + "." + to_string((n >> 8) & 255) + "." + to_string(n & 255); }
static uint32_t mask_of(int p) { return p ? (uint32_t)(0xFFFFFFFFULL << (32 - p)) : 0; }
static string bin32(uint32_t n) {
    string s; for (int sh : {24, 16, 8, 0}) { if (!s.empty()) s += '.'; for (int b = 7; b >= 0; b--) s += ((n >> (sh + b)) & 1) ? '1' : '0'; }
    return s;
}
static bool parse(const string& cidr, uint32_t& ip, int& p) {
    size_t sl = cidr.find('/'); if (sl == string::npos) { cerr << "Error: use  a.b.c.d/prefix" << endl; return false; }
    p = atoi(cidr.substr(sl + 1).c_str());
    if (p < 0 || p > 32) { cerr << "Error: prefix must be 0-32" << endl; return false; }
    string host = cidr.substr(0, sl); istringstream i(host); string o; int cnt = 0;
    while (getline(i, o, '.')) { if (atoi(o.c_str()) < 0 || atoi(o.c_str()) > 255) { cerr << "Error: bad octet " << o << endl; return false; } cnt++; }
    if (cnt != 4) { cerr << "Error: use  a.b.c.d/prefix" << endl; return false; }
    ip = to_int(host); return true;
}
struct Desc { string network, mask, wildcard, broadcast, first, last; long long hosts; };
static Desc describe(uint32_t net, int p) {
    uint32_t mask = mask_of(p), bc = net | ~mask;
    Desc d; d.network = to_str(net); d.mask = to_str(mask); d.wildcard = to_str(~mask); d.broadcast = to_str(bc);
    d.hosts = p < 31 ? max((1LL << (32 - p)) - 2, 0LL) : (p == 31 ? 2 : 1);
    d.first = p < 31 ? to_str(net + 1) : to_str(net); d.last = p < 31 ? to_str(bc - 1) : to_str(bc);
    return d;
}
static string cls(uint32_t ip) { uint32_t f = ip >> 24; return f < 128 ? "A" : f < 192 ? "B" : f < 224 ? "C" : f < 240 ? "D (multicast)" : "E"; }

static void info(const string& cidr) {
    uint32_t ip; int p; if (!parse(cidr, ip, p)) return;
    uint32_t mask = mask_of(p), net = ip & mask; Desc d = describe(net, p);
    printf("Address        : %s/%d   (class %s)\n", to_str(ip).c_str(), p, cls(ip).c_str());
    printf("Binary address : %s\n", bin32(ip).c_str());
    printf("Binary mask    : %s\n", bin32(mask).c_str());
    printf("Subnet mask    : %s      Wildcard: %s\n", d.mask.c_str(), d.wildcard.c_str());
    printf("Network address: %s   (IP AND mask)\n", d.network.c_str());
    printf("Broadcast      : %s\n", d.broadcast.c_str());
    printf("Host range     : %s - %s\n", d.first.c_str(), d.last.c_str());
    printf("Usable hosts   : %lld   (2^%d - 2)\n", d.hosts, 32 - p);
}
static void row(int i, uint32_t net, int p, const string& label = "") {
    Desc d = describe(net, p);
    printf("%-3d%-10s%-19s%-17s%-33s%-16s%lld\n", i, label.c_str(), (d.network + "/" + to_string(p)).c_str(), d.mask.c_str(),
           (d.first + " - " + d.last).c_str(), d.broadcast.c_str(), d.hosts);
}
static void head() { printf("%-3s%-10s%-19s%-17s%-33s%-16s%s\n", "#", "need", "Network", "Mask", "Usable range", "Broadcast", "Hosts"); }

static void split(const string& cidr, int n) {
    uint32_t ip; int p; if (!parse(cidr, ip, p)) return;
    int bits = 0; while ((1 << bits) < n) bits++;                       // borrow bits: 2^bits >= n
    int newp = p + bits;
    if (newp > 30) { cout << "Cannot split that far." << endl; return; }
    printf("Borrow %d bit(s) -> /%d becomes /%d; %d subnets of %lld hosts each\n\n", bits, p, newp, 1 << bits, (1LL << (32 - newp)) - 2);
    head();
    uint32_t base = ip & mask_of(p);
    for (int i = 0; i < (1 << bits); i++) row(i + 1, base + (uint32_t)i * (1u << (32 - newp)), newp);
}
static void vlsm(const string& cidr, vector<int> needs) {
    uint32_t ip; int p; if (!parse(cidr, ip, p)) return;
    uint64_t base = ip & mask_of(p), cur = base, end = base + (1ULL << (32 - p));
    head();
    sort(needs.rbegin(), needs.rend());                                  // biggest requirement first = no wasted space
    for (size_t i = 0; i < needs.size(); i++) {
        int hb = 2; while ((1LL << hb) - 2 < needs[i]) hb++;             // host bits so that 2^hb - 2 >= h
        uint64_t size = 1ULL << hb;
        if (cur + size > end) { printf("-- not enough space for %d hosts\n", needs[i]); return; }
        row((int)i + 1, (uint32_t)cur, 32 - hb, to_string(needs[i])); cur += size;
    }
    printf("\nUnused space left: %llu addresses\n", (unsigned long long)(end - cur));
}
static string ask(const string& p) { cout << p; string s; getline(cin, s); size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r"); return a == string::npos ? "" : s.substr(a, b - a + 1); }
static void menu() {
    while (true) {
        string c = ask("\n1) Subnet info  2) Split into N equal subnets  3) VLSM  0) Exit : ");
        if (!cin || c == "0") break;
        if (c == "1") info(ask("IP/prefix (e.g. 192.168.10.77/26): "));
        else if (c == "2") { string net = ask("Network/prefix: "); int n = atoi(ask("Number of subnets: ").c_str()); split(net, n); }
        else if (c == "3") {
            string net = ask("Network/prefix: "); string h = ask("Hosts per subnet, space separated: ");
            istringstream i(h); vector<int> v; int x; while (i >> x) v.push_back(x); vlsm(net, v);
        }
    }
}
int main(int argc, char** argv) {
    if (argc < 2) { menu(); return 0; }
    string m = argv[1];
    if (m == "info" && argc > 2) info(argv[2]);
    else if (m == "split" && argc > 3) split(argv[2], atoi(argv[3]));
    else if (m == "vlsm" && argc > 3) { vector<int> v; for (int i = 3; i < argc; i++) v.push_back(atoi(argv[i])); vlsm(argv[2], v); }
    else cout << "usage: info a.b.c.d/p | split a.b.c.d/p N | vlsm a.b.c.d/p h1 h2 ..." << endl;
}
