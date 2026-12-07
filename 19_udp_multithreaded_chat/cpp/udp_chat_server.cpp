// MULTITHREADED UDP chat SERVER. UDP has no connections, so the server remembers each client's (IP, port).
// Main thread receives datagrams; a pool of 4 worker threads processes them and broadcasts to everybody else.
// Protocol (text datagrams):  JOIN|name   MSG|text   QUIT        Usage: ./udp_chat_server [port=5400]
#include "net_compat.h"
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <map>
using namespace std;

struct Job { sockaddr_in from; string text; };
static queue<Job> jobs; static mutex qm; static condition_variable qcv;       // work queue for the pool
static map<string, pair<sockaddr_in, string>> clients;                          // "ip:port" -> (address, name)
static mutex cm;                                                                // protects 'clients'
static sock_t sock;

static void broadcast(const string& msg, const string& except) {                // caller holds cm
    for (auto& kv : clients) if (kv.first != except) udp_send(sock, msg, kv.second.first);
}
static void process(const Job& j) {
    string key = addr_str(j.from);
    vector<string> f = split(j.text, '|', 2);
    lock_guard<mutex> g(cm);
    if (f[0] == "JOIN" && f.size() > 1) {
        clients[key] = {j.from, f[1]};
        cout << f[1] << " joined from /" << key << "  (online: " << clients.size() << ")" << endl;
        broadcast("*** " + f[1] + " joined ***", key);
    } else if (f[0] == "MSG" && f.size() > 1) {
        auto it = clients.find(key);
        if (it == clients.end()) { udp_send(sock, string("Send JOIN|yourname first."), j.from); return; }
        cout << "[" << it->second.second << "] " << f[1] << endl;
        broadcast(it->second.second + ": " + f[1], key);
    } else if (f[0] == "QUIT") {
        auto it = clients.find(key);
        if (it != clients.end()) {
            string name = it->second.second; clients.erase(it);
            cout << name << " left  (online: " << clients.size() << ")" << endl;
            broadcast("*** " + name + " left ***", key);
        }
    }
}
static void worker() {
    while (true) {
        unique_lock<mutex> l(qm);
        qcv.wait(l, [] { return !jobs.empty(); });
        Job j = jobs.front(); jobs.pop(); l.unlock();
        process(j);
    }
}
int main(int argc, char** argv) {
    int port = argc > 1 ? atoi(argv[1]) : 5400;
    sock = udp_socket(port);
    for (int i = 0; i < 4; i++) thread(worker).detach();
    cout << "UDP chat server listening on UDP " << port << endl;
    while (true) {
        char buf[1024]; Job j;
        int n = udp_recv(sock, buf, sizeof buf, &j.from);
        if (n < 0) continue;
        j.text.assign(buf, n);
        { lock_guard<mutex> l(qm); jobs.push(j); }                                // hand the datagram to a worker thread
        qcv.notify_one();
    }
}
