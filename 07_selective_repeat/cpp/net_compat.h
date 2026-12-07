// net_compat.h - tiny portable socket helper for the C++ programs (Linux/macOS and Windows/MinGW).
//   Linux  : g++ -std=c++17 -pthread prog.cpp -o prog
//   Windows: g++ -std=c++17 prog.cpp -o prog.exe -lws2_32 -pthread
#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <iostream>

#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  typedef SOCKET sock_t;
  typedef int addrlen_t;
  struct WSAInit { WSAInit() { WSADATA d; WSAStartup(MAKEWORD(2, 2), &d); } ~WSAInit() { WSACleanup(); } };
  static WSAInit _wsa_init;
  inline void close_sock(sock_t s) { closesocket(s); }
  inline void shutdown_both(sock_t s) { shutdown(s, SD_BOTH); }
  inline bool timed_out() { return WSAGetLastError() == WSAETIMEDOUT; }
#else
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #include <netdb.h>
  #include <cerrno>
  #include <csignal>
  typedef int sock_t;
  typedef socklen_t addrlen_t;
  #ifndef INVALID_SOCKET
  #define INVALID_SOCKET (-1)
  #endif
  inline void close_sock(sock_t s) { close(s); }
  inline void shutdown_both(sock_t s) { shutdown(s, SHUT_RDWR); }
  inline bool timed_out() { return errno == EAGAIN || errno == EWOULDBLOCK; }
  struct IgnoreSigpipe { IgnoreSigpipe() { signal(SIGPIPE, SIG_IGN); } };
  static IgnoreSigpipe _ign_sigpipe;
#endif

// ---------- addresses ----------
inline sockaddr_in make_addr(const std::string& host, int port) {
    sockaddr_in a; memset(&a, 0, sizeof a);
    a.sin_family = AF_INET; a.sin_port = htons((uint16_t)port);
    addrinfo hints, *res = nullptr; memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    if (getaddrinfo(host.c_str(), nullptr, &hints, &res) != 0 || !res) { std::cerr << "Cannot resolve " << host << "\n"; exit(1); }
    a.sin_addr = ((sockaddr_in*)res->ai_addr)->sin_addr;
    freeaddrinfo(res);
    return a;
}
inline std::string addr_str(const sockaddr_in& a) {
    char buf[64]; inet_ntop(AF_INET, (void*)&a.sin_addr, buf, sizeof buf);
    return std::string(buf) + ":" + std::to_string(ntohs(a.sin_port));
}

// ---------- TCP ----------
inline sock_t tcp_listen(int port) {
    sock_t s = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1; setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&yes, sizeof yes);
    sockaddr_in a; memset(&a, 0, sizeof a);
    a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_ANY); a.sin_port = htons((uint16_t)port);
    if (bind(s, (sockaddr*)&a, sizeof a) < 0) { perror("bind"); exit(1); }
    listen(s, 16);
    return s;
}
inline sock_t tcp_accept(sock_t srv, sockaddr_in* peer = nullptr) {
    sockaddr_in a; addrlen_t len = sizeof a;
    sock_t c = accept(srv, (sockaddr*)&a, &len);
    if (peer) *peer = a;
    return c;
}
inline sock_t tcp_connect(const std::string& host, int port) {
    sock_t s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a = make_addr(host, port);
    if (connect(s, (sockaddr*)&a, sizeof a) < 0) { perror("connect"); exit(1); }
    return s;
}
inline bool send_all(sock_t s, const void* p, size_t n) {
    const char* c = (const char*)p;
    while (n > 0) { int k = send(s, c, (int)n, 0); if (k <= 0) return false; c += k; n -= k; }
    return true;
}
inline bool recv_all(sock_t s, void* p, size_t n) {          // read exactly n bytes
    char* c = (char*)p;
    while (n > 0) { int k = recv(s, c, (int)n, 0); if (k <= 0) return false; c += k; n -= k; }
    return true;
}
inline bool recv_line(sock_t s, std::string& line) {          // read up to '\n' (not included)
    line.clear(); char ch;
    while (true) {
        int k = recv(s, &ch, 1, 0);
        if (k <= 0) return !line.empty();
        if (ch == '\n') { if (!line.empty() && line.back() == '\r') line.pop_back(); return true; }
        line += ch;
    }
}
inline bool send_line(sock_t s, const std::string& line) { std::string t = line + "\n"; return send_all(s, t.data(), t.size()); }

// ---------- Java DataInputStream / DataOutputStream compatible helpers (big-endian) ----------
inline bool write_int(sock_t s, int32_t v) { uint32_t n = htonl((uint32_t)v); return send_all(s, &n, 4); }
inline bool write_long(sock_t s, int64_t v) {
    unsigned char b[8]; for (int i = 0; i < 8; i++) b[i] = (unsigned char)((uint64_t)v >> (56 - 8 * i));
    return send_all(s, b, 8);
}
inline bool write_utf(sock_t s, const std::string& str) {      // 2-byte length + bytes (plain ASCII/UTF-8 text)
    uint16_t n = htons((uint16_t)str.size());
    return send_all(s, &n, 2) && send_all(s, str.data(), str.size());
}
inline bool read_int(sock_t s, int32_t& v) { uint32_t n; if (!recv_all(s, &n, 4)) return false; v = (int32_t)ntohl(n); return true; }
inline bool read_long(sock_t s, int64_t& v) {
    unsigned char b[8]; if (!recv_all(s, b, 8)) return false;
    uint64_t x = 0; for (int i = 0; i < 8; i++) x = (x << 8) | b[i];
    v = (int64_t)x; return true;
}
inline bool read_utf(sock_t s, std::string& str) {
    uint16_t n; if (!recv_all(s, &n, 2)) return false;
    n = ntohs(n); str.assign(n, '\0');
    return n == 0 || recv_all(s, &str[0], n);
}

inline bool write_double(sock_t s, double v) {                  // IEEE-754, big-endian (Java writeDouble)
    uint64_t u; memcpy(&u, &v, 8);
    unsigned char b[8]; for (int i = 0; i < 8; i++) b[i] = (unsigned char)(u >> (56 - 8 * i));
    return send_all(s, b, 8);
}
inline bool read_double(sock_t s, double& v) {
    unsigned char b[8]; if (!recv_all(s, b, 8)) return false;
    uint64_t u = 0; for (int i = 0; i < 8; i++) u = (u << 8) | b[i];
    memcpy(&v, &u, 8); return true;
}

// ---------- UDP ----------
inline sock_t udp_socket(int bind_port = -1) {                  // bind_port < 0 : random local port (client)
    sock_t s = socket(AF_INET, SOCK_DGRAM, 0);
#ifdef _WIN32
    { DWORD bytes = 0; BOOL off = FALSE;                         // Windows: do not turn "peer not listening yet" (ICMP) into a recv error
      WSAIoctl(s, 0x9800000C /* SIO_UDP_CONNRESET */, &off, sizeof off, NULL, 0, &bytes, NULL, NULL); }
#endif
    if (bind_port >= 0) {
        int yes = 1; setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&yes, sizeof yes);
        sockaddr_in a; memset(&a, 0, sizeof a);
        a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_ANY); a.sin_port = htons((uint16_t)bind_port);
        if (bind(s, (sockaddr*)&a, sizeof a) < 0) { perror("bind"); exit(1); }
    }
    return s;
}
inline void set_recv_timeout(sock_t s, int ms) {               // ms <= 0 : block forever
#ifdef _WIN32
    DWORD t = ms > 0 ? ms : 0; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&t, sizeof t);
#else
    timeval tv; tv.tv_sec = ms / 1000; tv.tv_usec = (ms % 1000) * 1000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
#endif
}
inline int udp_send(sock_t s, const void* data, size_t n, const sockaddr_in& to) {
    return (int)sendto(s, (const char*)data, (int)n, 0, (const sockaddr*)&to, sizeof to);
}
inline int udp_send(sock_t s, const std::string& text, const sockaddr_in& to) { return udp_send(s, text.data(), text.size(), to); }
// returns bytes received, -1 on error/timeout (check timed_out())
inline int udp_recv(sock_t s, void* buf, size_t cap, sockaddr_in* from = nullptr) {
    sockaddr_in a; addrlen_t len = sizeof a;
    int k = (int)recvfrom(s, (char*)buf, (int)cap, 0, (sockaddr*)&a, &len);
    if (from) *from = a;
    return k;
}
inline std::vector<std::string> split(const std::string& s, char sep, int maxparts = 0) {
    std::vector<std::string> out; size_t start = 0;
    while (true) {
        size_t p = s.find(sep, start);
        if (p == std::string::npos || (maxparts > 0 && (int)out.size() == maxparts - 1)) { out.push_back(s.substr(start)); break; }
        out.push_back(s.substr(start, p - start)); start = p + 1;
    }
    return out;
}
