// UDP sender for the Wireshark packet-format demo: one datagram to port 5005
#include "net_compat.h"
using namespace std;
int main() {
    sock_t s = udp_socket();
    sockaddr_in to = make_addr("127.0.0.1", 5005);
    udp_send(s, string("Hello from CN Lab"), to);
    cout << "sent" << endl;
    close_sock(s);
}
