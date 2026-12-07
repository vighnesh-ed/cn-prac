// TCP server for the Wireshark packet-format demo (port 5006). Capture: tcp.port == 5006 -> SYN, SYN-ACK, ACK, data, FIN
#include "net_compat.h"
using namespace std;
int main() {
    sock_t srv = tcp_listen(5006);
    cout << "TCP server waiting on 127.0.0.1:5006 ..." << endl;
    sock_t c = tcp_accept(srv);
    char buf[100]; int n = recv(c, buf, sizeof buf, 0);
    cout << "got " << string(buf, n > 0 ? n : 0) << endl;
    send_all(c, "ack from server", 15);
    close_sock(c); close_sock(srv);
}
