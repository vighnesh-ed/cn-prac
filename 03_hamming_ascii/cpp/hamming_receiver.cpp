// Hamming RECEIVER (peer 2) - detects AND corrects one wrong bit per character. Run first.
//   ./hamming_receiver [port=7000] [dataBits=8]
#include "net_compat.h"
#include "hamming.h"
using namespace std;
int main(int argc, char** argv) {
    int port = argc > 1 ? atoi(argv[1]) : 7000;
    int m    = argc > 2 ? atoi(argv[2]) : 8;
    sock_t srv = tcp_listen(port);
    cout << "Hamming receiver waiting on TCP " << port << " ..." << endl;
    sock_t c = tcp_accept(srv);
    string line; recv_line(c, line);
    string text;
    for (const string& cw : split(line, ' ')) {
        if (cw.empty()) continue;
        int err; int ch = hamming_decode(cw, m, err);
        if (err == 0) cout << cw << " -> no error      -> '" << (char)ch << "'" << endl;
        else cout << cw << " -> error at position " << err << " (from right) CORRECTED -> '" << (char)ch << "'" << endl;
        text += (char)ch;
    }
    cout << "Recovered message: " << text << endl;
    close_sock(c); close_sock(srv);
}
