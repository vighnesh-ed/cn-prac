// One-bit sliding window (Stop-and-Wait ARQ) - SENDER (peer 1).
// Usage: ./one_bit_sender [receiverIP=127.0.0.1] [port=6000] [totalFrames=6]
#include "net_compat.h"
using namespace std;
int main(int argc, char** argv) {
    string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int port  = argc > 2 ? atoi(argv[2]) : 6000;
    int total = argc > 3 ? atoi(argv[3]) : 6;
    sock_t s = udp_socket();
    set_recv_timeout(s, 1000);                              // retransmission timer = 1 second
    sockaddr_in to = make_addr(ip, port);
    int bit = 0;                                            // window size 1 -> sequence number is a single bit
    for (int i = 0; i < total; i++) {
        string frame = "DATA|" + to_string(bit) + "|Message " + to_string(i);
        bool acked = false;
        while (!acked) {
            udp_send(s, frame, to);
            cout << "SEND  frame " << i << " (seq bit " << bit << ")" << endl;
            char buf[64];
            int n = udp_recv(s, buf, sizeof buf);           // wait for the ACK (max 1 s)
            if (n < 0) { cout << "TIMEOUT -> retransmit frame " << i << endl; continue; }      // timeout (any receive error counts as "no ACK")
            string ack(buf, n > 0 ? n : 0);
            if (ack == "ACK|" + to_string(bit)) { cout << "ACK   received: " << ack << "  -> next frame" << endl; acked = true; }
            else cout << "IGNORE stale " << ack << endl;
        }
        bit ^= 1;                                           // flip 0 <-> 1 for the next frame
    }
    cout << "All " << total << " frames delivered and acknowledged." << endl;
    close_sock(s);
}
