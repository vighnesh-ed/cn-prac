// UDP receiver for the Wireshark packet-format demo (port 5005). Capture: udp.port == 5005
#include "net_compat.h"
using namespace std;
int main() {
    sock_t r = udp_socket(5005);
    cout << "listening on UDP 5005 ..." << endl;
    char buf[1024]; sockaddr_in from;
    int n = udp_recv(r, buf, sizeof buf, &from);
    cout << "got " << string(buf, n > 0 ? n : 0) << " from " << addr_str(from) << endl;
    close_sock(r);
}
