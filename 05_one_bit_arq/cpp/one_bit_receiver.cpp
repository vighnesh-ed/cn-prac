// One-bit sliding window (Stop-and-Wait ARQ) - RECEIVER (peer 2). Run this first.
// Usage: ./one_bit_receiver [port=6000] [lossPercent=25] [totalFrames=6]
#include "net_compat.h"
#include "java_random.h"
using namespace std;
int main(int argc, char** argv) {
    int port  = argc > 1 ? atoi(argv[1]) : 6000;
    int loss  = argc > 2 ? atoi(argv[2]) : 25;
    int total = argc > 3 ? atoi(argv[3]) : 6;
    sock_t s = udp_socket(port);                            // bind: wait for datagrams on this port
    set_recv_timeout(s, 4000);
    JavaRandom rnd(7);                                      // fixed seed -> same "losses" every run (same as the Java version)
    int expected = 0, delivered = 0;
    cout << "Receiver listening on UDP " << port << " (simulated loss " << loss << "%)" << endl;
    while (true) {
        char buf[1024]; sockaddr_in from;
        int n = udp_recv(s, buf, sizeof buf, &from);
        if (n < 0) { if (delivered >= total) break; continue; }
        vector<string> f = split(string(buf, n), '|', 3);   // DATA|bit|text
        int bit = atoi(f[1].c_str());
        if (rnd.nextInt(100) < loss) { cout << "DATA bit=" << bit << " LOST (simulated) - no ACK sent" << endl; continue; }
        if (bit == expected) {
            cout << "DATA bit=" << bit << " accepted -> delivered: \"" << f[2] << "\"" << endl;
            expected ^= 1; delivered++;                     // flip the expected bit 0 <-> 1
        } else cout << "DATA bit=" << bit << " is a DUPLICATE -> discarded, ACK again" << endl;
        if (rnd.nextInt(100) < loss) { cout << "ACK  " << bit << " LOST (simulated)" << endl; continue; }
        udp_send(s, "ACK|" + to_string(bit), from);
        cout << "ACK  " << bit << " sent" << endl;
    }
    cout << "Receiver done. Frames delivered in order: " << delivered << endl;
    close_sock(s);
}
