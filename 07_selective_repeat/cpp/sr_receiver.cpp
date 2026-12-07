// Selective Repeat RECEIVER (peer 2). Buffers out-of-order frames, ACKs each frame individually.
// Usage: ./sr_receiver [port=6200] [lossPercent=20] [totalFrames=10] [windowSize=4]
#include "net_compat.h"
#include "java_random.h"
using namespace std;
int main(int argc, char** argv) {
    int port  = argc > 1 ? atoi(argv[1]) : 6200;
    int loss  = argc > 2 ? atoi(argv[2]) : 20;
    int total = argc > 3 ? atoi(argv[3]) : 10;
    int N     = argc > 4 ? atoi(argv[4]) : 4;
    sock_t s = udp_socket(port);
    set_recv_timeout(s, 5000);
    JavaRandom rnd(5);
    vector<string> buf(total); vector<char> have(total, 0);  // receive buffer
    int rcvBase = 0;                                        // next frame to deliver to the application
    cout << "SR receiver on UDP " << port << ", simulated loss " << loss << "%" << endl;
    while (true) {
        char raw[256]; sockaddr_in from;
        int n = udp_recv(s, raw, sizeof raw, &from);
        if (n < 0) { if (rcvBase >= total) break; else continue; }
        vector<string> f = split(string(raw, n), '|', 3);
        int seq = atoi(f[1].c_str());
        if (rnd.nextInt(100) < loss) { cout << "Frame " << seq << " LOST (simulated)" << endl; continue; }
        if (seq >= rcvBase - N && seq < rcvBase + N) {      // inside window (or an old one whose ACK was lost)
            if (seq >= rcvBase && seq < total && !have[seq]) {
                buf[seq] = f[2]; have[seq] = 1;
                cout << "Frame " << seq << " received" << (seq == rcvBase ? "" : " (buffered, out of order)") << endl;
            } else cout << "Frame " << seq << " duplicate -> re-ACK" << endl;
            udp_send(s, "ACK|" + to_string(seq), from);     // individual ACK
            cout << "   ACK " << seq << " sent" << endl;
            while (rcvBase < total && have[rcvBase]) {      // deliver everything now in order
                cout << "   >> delivered to application: \"" << buf[rcvBase] << "\"" << endl;
                rcvBase++;
            }
        }
    }
    cout << "Receiver done. Delivered " << rcvBase << " frames in order." << endl;
    close_sock(s);
}
