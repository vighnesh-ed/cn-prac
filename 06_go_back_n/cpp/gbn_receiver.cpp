// Go-Back-N RECEIVER (peer 2). Run first.
// Usage: ./gbn_receiver [port=6100] [lossPercent=20] [totalFrames=10]
#include "net_compat.h"
#include "java_random.h"
using namespace std;
int main(int argc, char** argv) {
    int port  = argc > 1 ? atoi(argv[1]) : 6100;
    int loss  = argc > 2 ? atoi(argv[2]) : 20;
    int total = argc > 3 ? atoi(argv[3]) : 10;
    sock_t s = udp_socket(port);
    set_recv_timeout(s, 5000);
    JavaRandom rnd(3);
    int expected = 0;                                       // receiver window size is 1 in GBN
    cout << "GBN receiver on UDP " << port << ", simulated loss " << loss << "%" << endl;
    while (true) {
        char buf[256]; sockaddr_in from;
        int n = udp_recv(s, buf, sizeof buf, &from);
        if (n < 0) { if (expected >= total) break; else continue; }
        int seq = atoi(split(string(buf, n), '|')[1].c_str());
        if (rnd.nextInt(100) < loss) { cout << "Frame " << seq << " LOST (simulated)" << endl; continue; }
        if (seq == expected) { cout << "Frame " << seq << " in order -> delivered" << endl; expected++; }
        else cout << "Frame " << seq << " OUT OF ORDER (expected " << expected << ") -> discarded" << endl;
        udp_send(s, "ACK|" + to_string(expected), from);    // cumulative ACK = next frame I want
        cout << "   ACK " << expected << " sent" << endl;
    }
    cout << "Receiver done. Delivered " << expected << " frames in order." << endl;
    close_sock(s);
}
