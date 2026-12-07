// MULTITHREADED TCP chat CLIENT: main thread reads the keyboard and sends, a second thread prints what the server sends.
// Usage: ./chat_client [serverIP=127.0.0.1] [port=5300]       type /quit to leave
#include "net_compat.h"
#include <thread>
#include <atomic>
#include <chrono>
#include <algorithm>
using namespace std;
int main(int argc, char** argv) {
    string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int port  = argc > 2 ? atoi(argv[2]) : 5300;
    sock_t s = tcp_connect(ip, port);
    atomic<bool> done(false);
    thread receiver([&]() {                                          // thread 2: incoming messages
        string line;
        while (recv_line(s, line)) { cout << line << endl; }
        cout << "[connection closed]" << endl;
        done = true;
    });
    string line;
    while (getline(cin, line)) {                                     // thread 1 (main): keyboard
        send_line(s, line);
        string up = line; transform(up.begin(), up.end(), up.begin(), ::toupper);
        if (up == "/QUIT") break;
    }
    for (int i = 0; i < 15 && !done; i++) this_thread::sleep_for(chrono::milliseconds(100));   // wait up to 1.5 s for the server to hang up
    shutdown_both(s);                                                // unblocks the receiver thread
    receiver.join();
    close_sock(s);
}
