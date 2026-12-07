// DNS lookup in C++:  1) URL -> IP address(es)   2) IP address -> URL (reverse lookup)
//   ./dns_lookup                 (menu)       ./dns_lookup google.com      ./dns_lookup 8.8.8.8   (auto-detects)
// getaddrinfo() = forward lookup (A/AAAA records);  getnameinfo() = reverse lookup (PTR record).
#include "net_compat.h"
#include <algorithm>
#include <set>
#ifndef _WIN32
  #include <netdb.h>
#endif
using namespace std;

static string clean(string s) {                                   // accept "https://www.google.com/path" too
    size_t p = s.find("://");
    if (p != string::npos && p > 0 && all_of(s.begin(), s.begin() + p, [](char c) { return isalpha((unsigned char)c); })) s = s.substr(p + 3);
    size_t q = s.find_first_of("/:");
    return q == string::npos ? s : s.substr(0, q);
}
static void url_to_ip(const string& url) {
    string host = clean(url);
    addrinfo hints; memset(&hints, 0, sizeof hints); hints.ai_family = AF_UNSPEC; hints.ai_socktype = SOCK_STREAM;
    addrinfo* res = nullptr;
    if (getaddrinfo(host.c_str(), nullptr, &hints, &res) != 0 || !res) {
        cout << "Could not resolve '" << host << "' (no such host / no DNS access)." << endl; return;
    }
    cout << "Host " << host << " resolves to:" << endl;
    set<string> seen;
    for (addrinfo* a = res; a; a = a->ai_next) {
        char buf[INET6_ADDRSTRLEN];
        if (a->ai_family == AF_INET) inet_ntop(AF_INET, &((sockaddr_in*)a->ai_addr)->sin_addr, buf, sizeof buf);
        else if (a->ai_family == AF_INET6) inet_ntop(AF_INET6, &((sockaddr_in6*)a->ai_addr)->sin6_addr, buf, sizeof buf);
        else continue;
        if (seen.insert(buf).second) cout << "   " << buf << (a->ai_family == AF_INET6 ? "  (IPv6)" : "  (IPv4)") << endl;
    }
    freeaddrinfo(res);
}
static void ip_to_url(const string& ip) {
    sockaddr_storage ss; memset(&ss, 0, sizeof ss); int len;
    sockaddr_in* a4 = (sockaddr_in*)&ss; sockaddr_in6* a6 = (sockaddr_in6*)&ss;
    if (inet_pton(AF_INET, ip.c_str(), &a4->sin_addr) == 1) { a4->sin_family = AF_INET; len = sizeof(sockaddr_in); }
    else if (inet_pton(AF_INET6, ip.c_str(), &a6->sin6_addr) == 1) { a6->sin6_family = AF_INET6; len = sizeof(sockaddr_in6); }
    else { cout << "'" << ip << "' is not a valid IP address." << endl; return; }
    char host[1025];
    if (getnameinfo((sockaddr*)&ss, len, host, sizeof host, nullptr, 0, NI_NAMEREQD) == 0) cout << "IP " << ip << " -> " << host << endl;
    else cout << "No reverse DNS (PTR) record for " << ip << endl;
}
static void lookup(const string& s) {
    bool digitsDots = !s.empty() && all_of(s.begin(), s.end(), [](char c) { return isdigit((unsigned char)c) || c == '.'; });
    bool v6 = s.find(':') != string::npos && all_of(s.begin(), s.end(), [](char c) { return isxdigit((unsigned char)c) || c == ':' || c == '.'; });
    if (digitsDots || v6) ip_to_url(s); else url_to_ip(s);                       // IPv4 / IPv6 literal, else a URL
}
static string trim(const string& s) { size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n"); return a == string::npos ? "" : s.substr(a, b - a + 1); }
int main(int argc, char** argv) {
    if (argc > 1) { lookup(argv[1]); return 0; }
    while (true) {
        cout << "\n1) URL -> IP   2) IP -> URL   0) Exit : ";
        string c; if (!getline(cin, c)) break; c = trim(c);
        if (c == "0") break;
        if (c == "1") { cout << "Enter URL / hostname: "; string u; getline(cin, u); url_to_ip(trim(u)); }
        else if (c == "2") { cout << "Enter IP address: "; string u; getline(cin, u); ip_to_url(trim(u)); }
        else cout << "Invalid choice." << endl;
    }
}
