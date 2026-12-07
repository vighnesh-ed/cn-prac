// TCP client for the Wireshark packet-format demo (connect = three-way handshake SYN, SYN-ACK, ACK)
#include "net_compat.h"
using namespace std;
int main() {
    sock_t s = tcp_connect("127.0.0.1", 5006);
    const char* msg = "Hello from CN Lab";
    send_all(s, msg, strlen(msg));
    char buf[100]; int n = recv(s, buf, sizeof buf, 0);
    cout << string(buf, n > 0 ? n : 0) << endl;
    close_sock(s);
}
