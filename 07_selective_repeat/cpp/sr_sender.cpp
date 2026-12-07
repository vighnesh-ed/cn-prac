// Selective Repeat SENDER (peer 1). Each frame has its own timer; only the lost frame is resent.
// Usage: ./sr_sender [receiverIP=127.0.0.1] [port=6200] [totalFrames=10] [windowSize=4]
#include "net_compat.h"
#include <chrono>
using namespace std;
static long long now_ms() { return chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now().time_since_epoch()).count(); }
static void send_frame(sock_t s, const sockaddr_in& to, int seq, const char* what) {
    udp_send(s, "DATA|" + to_string(seq) + "|Message " + to_string(seq), to);
    cout << "SEND frame " << seq << " (" << what << ")" << endl;
}
int main(int argc, char** argv) {
    string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int port  = argc > 2 ? atoi(argv[2]) : 6200;
    int total = argc > 3 ? atoi(argv[3]) : 10;
    int N     = argc > 4 ? atoi(argv[4]) : 4;
    sock_t s = udp_socket();
    set_recv_timeout(s, 100);                               // poll every 100 ms
    sockaddr_in to = make_addr(ip, port);
    vector<char> acked(total, 0); vector<long long> sentAt(total, 0);
    int base = 0, next = 0;
    while (base < total) {
        while (next < base + N && next < total) { send_frame(s, to, next, "sent"); sentAt[next] = now_ms(); next++; }
        char buf[64];
        int n = udp_recv(s, buf, sizeof buf);
        if (n > 0) {
            int k = atoi(split(string(buf, n), '|')[1].c_str());
            if (k >= 0 && k < total && !acked[k]) { acked[k] = 1; cout << "ACK " << k << " received" << endl; }
            while (base < total && acked[base]) base++;     // slide window past ACKed frames
            cout << "   window base = " << base << endl;
        }
        for (int i = base; i < next; i++)
            if (!acked[i] && now_ms() - sentAt[i] > 1000) {
                cout << "TIMEOUT frame " << i << " -> resend ONLY frame " << i << endl;
                send_frame(s, to, i, "resent");
                sentAt[i] = now_ms();
            }
    }
    cout << "All " << total << " frames acknowledged." << endl;
    close_sock(s);
}
