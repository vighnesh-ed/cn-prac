// MULTITHREADED TCP chat SERVER: one thread per client; every message is broadcast to all other clients.
// Usage: ./chat_server [port=5300]      Linux: g++ -std=c++17 -pthread    Windows(MinGW): add -lws2_32
#include "net_compat.h"
#include <thread>
#include <mutex>
#include <map>
#include <algorithm>
using namespace std;

static map<string, sock_t> clients;            // name -> socket
static mutex mtx;                              // protects 'clients' and serialises writes / console output

static void broadcast(const string& msg, const string& except) {       // caller must hold mtx
    for (auto& kv : clients) if (kv.first != except) send_line(kv.second, msg);
}
static bool blank(const string& s) { return s.find_first_not_of(" \t\r\n") == string::npos; }

static void handle(sock_t s, string who) {
    string name;
    send_line(s, "Enter your name:");
    bool ok = recv_line(s, name);
    {
        lock_guard<mutex> g(mtx);
        if (!ok || blank(name) || clients.count(name)) { send_line(s, "Name invalid or taken."); close_sock(s); return; }
        clients[name] = s;
        cout << name << " joined from /" << who << "  (online: " << clients.size() << ")" << endl;
        broadcast("*** " + name + " joined the chat ***", name);
    }
    string line;
    while (recv_line(s, line)) {
        string up = line; transform(up.begin(), up.end(), up.begin(), ::toupper);
        if (up == "/QUIT") break;
        lock_guard<mutex> g(mtx);
        cout << "[" << name << "] " << line << endl;
        broadcast(name + ": " + line, name);
    }
    {
        lock_guard<mutex> g(mtx);
        if (clients.erase(name)) {
            cout << name << " left  (online: " << clients.size() << ")" << endl;
            broadcast("*** " + name + " left the chat ***", name);
        }
    }
    close_sock(s);
}
int main(int argc, char** argv) {
    int port = argc > 1 ? atoi(argv[1]) : 5300;
    sock_t srv = tcp_listen(port);
    cout << "Chat server listening on TCP " << port << endl;
    while (true) {
        sockaddr_in peer; sock_t s = tcp_accept(srv, &peer);        // main thread only accepts...
        string a = addr_str(peer); a = a.substr(0, a.find(':'));
        thread(handle, s, a).detach();                              // ...and hands each client to its own thread
    }
}
