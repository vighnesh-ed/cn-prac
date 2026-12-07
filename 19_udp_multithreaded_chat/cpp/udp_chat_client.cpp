// MULTITHREADED UDP chat CLIENT: main thread sends what you type, a second thread prints what arrives.
// Usage: ./udp_chat_client <yourName> [serverIP=127.0.0.1] [port=5400]      type /quit to leave
#include "net_compat.h"
#include <thread>
#include <chrono>
#include <algorithm>
using namespace std;
int main(int argc, char** argv) {
    string name = argc > 1 ? argv[1] : "user";
    string ip   = argc > 2 ? argv[2] : "127.0.0.1";
    int port    = argc > 3 ? atoi(argv[3]) : 5400;
    sock_t s = udp_socket();                                        // random local port = our "address"
    sockaddr_in server = make_addr(ip, port);
    thread receiver([&]() {                                          // thread 2: receive
        char buf[1024];
        while (true) {
            int n = udp_recv(s, buf, sizeof buf);
            if (n < 0) break;
            cout << string(buf, n) << endl;
        }
    });
    receiver.detach();
    udp_send(s, "JOIN|" + name, server);
    string line;
    while (getline(cin, line)) {                                     // thread 1 (main): send
        string up = line; transform(up.begin(), up.end(), up.begin(), ::toupper);
        if (up == "/QUIT") break;
        udp_send(s, "MSG|" + line, server);
    }
    udp_send(s, string("QUIT"), server);
    this_thread::sleep_for(chrono::milliseconds(300));
    cout << "[left chat]" << endl;
    cout.flush();
    exit(0);                                                         // receiver thread is blocked in recvfrom: just leave
}
