// CRC RECEIVER (peer 2): DETECTS errors (remainder != 0) and tries to CORRECT a single-bit error
// by flipping each bit in turn until the remainder becomes zero.   ./crc_receiver [port=7100]   (run first)
#include "net_compat.h"
#include "crc.h"
using namespace std;
int main(int argc, char** argv) {
    int port = argc > 1 ? atoi(argv[1]) : 7100;
    sock_t srv = tcp_listen(port);
    cout << "CRC receiver waiting on TCP " << port << " ..." << endl;
    sock_t c = tcp_accept(srv);
    string line; recv_line(c, line);
    vector<string> p = split(line, ' ');
    string div = p[0], frame = p[1];
    int r = (int)div.size() - 1;
    cout << "Received frame : " << frame << endl;
    cout << "Remainder      : " << crc_remainder(frame, div) << endl;
    if (crc_ok(frame, div)) cout << "RESULT: no error detected." << endl;
    else {
        cout << "RESULT: ERROR DETECTED (remainder is not zero)." << endl;
        bool fixed = false;
        for (size_t i = 0; i < frame.size() && !fixed; i++) {      // single-bit correction by trial
            string t = frame; t[i] = t[i] == '0' ? '1' : '0';
            if (crc_ok(t, div)) { cout << "CORRECTED: flipping bit " << i << " gives remainder 0." << endl; frame = t; fixed = true; }
        }
        if (!fixed) cout << "Could not correct (more than one bit wrong) -> ask for retransmission." << endl;
    }
    cout << "Message        : " << crc_to_text(frame.substr(0, frame.size() - r)) << endl;
    close_sock(c); close_sock(srv);
}
