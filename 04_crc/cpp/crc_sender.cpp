// CRC SENDER (peer 1).  ./crc_sender <message> [ip=127.0.0.1] [port=7100] [divisor=10001000000100001] [flipBit=-1]
// Default divisor = CRC-16-CCITT (x^16 + x^12 + x^5 + 1).  flipBit = index (0-based, from left) to corrupt, -1 = none.
#include "net_compat.h"
#include "crc.h"
using namespace std;
int main(int argc, char** argv) {
    string msg = argc > 1 ? argv[1] : "Hello";
    string ip  = argc > 2 ? argv[2] : "127.0.0.1";
    int port   = argc > 3 ? atoi(argv[3]) : 7100;
    string div = argc > 4 ? argv[4] : "10001000000100001";
    int flip   = argc > 5 ? atoi(argv[5]) : -1;
    string data = crc_to_bits(msg), crc = crc_of(data, div), frame = data + crc;
    cout << "Data bits : " << data << "\nDivisor   : " << div << "\nCRC       : " << crc << "\nFrame     : " << frame << endl;
    if (flip >= 0) {
        frame[flip] = frame[flip] == '0' ? '1' : '0';
        cout << "Corrupted : " << frame << "   (bit " << flip << " flipped)" << endl;
    }
    sock_t s = tcp_connect(ip, port);
    send_line(s, div + " " + frame);                // receiver must know the generator polynomial
    close_sock(s);
    cout << "Frame sent." << endl;
}
