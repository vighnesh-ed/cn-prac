// Go-Back-N SENDER (peer 1).
// Usage: ./gbn_sender [receiverIP=127.0.0.1] [port=6100] [totalFrames=10] [windowSize=4]
#include "net_compat.h"
using namespace std;
int main(int argc, char** argv) {
    string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int port  = argc > 2 ? atoi(argv[2]) : 6100;
    int total = argc > 3 ? atoi(argv[3]) : 10;
    int N     = argc > 4 ? atoi(argv[4]) : 4;
    sock_t s = udp_socket();
    set_recv_timeout(s, 1000);                              // timer for the oldest unACKed frame
    sockaddr_in to = make_addr(ip, port);
    int base = 0, next = 0;                                 // base = oldest unACKed, next = next to send
    while (base < total) {
        while (next < base + N && next < total) {           // fill the window
            udp_send(s, "DATA|" + to_string(next) + "|Message " + to_string(next), to);
            cout << "SEND frame " << next << "   window [" << base << ".." << (base + N - 1) << "]" << endl;
            next++;
        }
        char buf[64];
        int n = udp_recv(s, buf, sizeof buf);
        if (n < 0) {
            cout << "TIMEOUT -> go back, resend from frame " << base << endl;
            next = base;                                    // retransmit the whole window
        } else {
            int ack = atoi(split(string(buf, n), '|')[1].c_str());
            if (ack > base) base = ack;                     // cumulative ACK slides the window
            cout << "ACK " << ack << " received -> base = " << base << endl;
        }
    }
    cout << "All " << total << " frames acknowledged." << endl;
    close_sock(s);
}
