// Hamming SENDER (peer 1).   ./hamming_sender <message> [ip=127.0.0.1] [port=7000] [dataBits=8] [flipPos=0] [flipChar=0]
// flipPos = bit position to flip counted from the RIGHT starting at 1 (0 = no error)
#include "net_compat.h"
#include "hamming.h"
using namespace std;
int main(int argc, char** argv) {
    string msg = argc > 1 ? argv[1] : "Hi";
    string ip  = argc > 2 ? argv[2] : "127.0.0.1";
    int port   = argc > 3 ? atoi(argv[3]) : 7000;
    int m      = argc > 4 ? atoi(argv[4]) : 8;
    int flipPos = argc > 5 ? atoi(argv[5]) : 0;
    int flipCh  = argc > 6 ? atoi(argv[6]) : 0;
    string out;
    for (size_t i = 0; i < msg.size(); i++) {
        string cw = hamming_encode((unsigned char)msg[i], m);
        cout << "'" << msg[i] << "' -> " << cw << endl;
        if ((int)i == flipCh && flipPos > 0) {
            int idx = (int)cw.size() - flipPos;
            cw[idx] = cw[idx] == '0' ? '1' : '0';
            cout << "   (error injected at position " << flipPos << ") -> " << cw << endl;
        }
        out += cw + " ";
    }
    out.pop_back();
    sock_t s = tcp_connect(ip, port);
    send_line(s, out);
    close_sock(s);
    cout << "Sent: " << out << endl;
}
