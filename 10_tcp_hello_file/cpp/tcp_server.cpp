// TCP menu SERVER (port 5000): 1 hello, 2 file transfer, 3 arithmetic, 4 trigonometry, 5 exit.
// Same wire format as TCPServer.java (readInt / readUTF / readLong / readDouble), so it works with the Java/Python clients.
#include "net_compat.h"
#include "jstr.h"
#include <cmath>
#include <fstream>
#include <algorithm>
using namespace std;

static const int PORT = 5000;

static void receive_file(sock_t c) {
    string name; int64_t size;
    read_utf(c, name); read_long(c, size);
    size_t slash = name.find_last_of("/\\"); if (slash != string::npos) name = name.substr(slash + 1);   // strip any path
    string outName = "received_" + name;
    ofstream f(outName, ios::binary);
    char buf[4096]; int64_t total = 0;
    while (total < size) {
        int want = (int)min<int64_t>(sizeof buf, size - total);
        int n = recv(c, buf, want, 0);
        if (n <= 0) { cerr << "Connection closed during file transfer." << endl; break; }
        f.write(buf, n); total += n;
    }
    cout << "File received: " << outName << endl;
    cout << "File size: " << size << " bytes" << endl;
}
static void arithmetic(sock_t c) {
    double a, b; string op;
    read_double(c, a); read_double(c, b); read_utf(c, op);
    double r;
    if (op == "+") r = a + b;
    else if (op == "-") r = a - b;
    else if (op == "*") r = a * b;
    else if (op == "/") { if (b == 0) { write_utf(c, "Error: Division by zero."); return; } r = a / b; }
    else { write_utf(c, "Invalid arithmetic operator."); return; }
    write_utf(c, "Result = " + jstr(r));
}
static void trigonometry(sock_t c) {
    string fn; double angle;
    read_utf(c, fn); read_double(c, angle);
    double rad = angle * 0.017453292519943295, r;
    string f = fn; transform(f.begin(), f.end(), f.begin(), ::tolower);
    if (f == "sin") r = sin(rad); else if (f == "cos") r = cos(rad); else if (f == "tan") r = tan(rad);
    else { write_utf(c, "Invalid trigonometric function."); return; }
    write_utf(c, fn + "(" + jstr(angle) + " degrees) = " + jstr(r));
}

int main() {
    cout << "===== TCP SERVER =====" << endl;
    sock_t srv = tcp_listen(PORT);
    cout << "Server started." << endl;
    cout << "Waiting for client on port " << PORT << "..." << endl;
    sockaddr_in peer; sock_t c = tcp_accept(srv, &peer);
    cout << "Client connected: /" << addr_str(peer).substr(0, addr_str(peer).find(':')) << endl;
    bool running = true;
    while (running) {
        int32_t choice;
        if (!read_int(c, choice)) break;
        switch (choice) {
            case 1: { string m; read_utf(c, m); cout << "Client says: " << m << endl; write_utf(c, "Hello Client! Message received by Server."); break; }
            case 2: receive_file(c); write_utf(c, "File received successfully by Server."); break;
            case 3: arithmetic(c); break;
            case 4: trigonometry(c); break;
            case 5: cout << "Client requested exit." << endl; write_utf(c, "Connection closed."); running = false; break;
            default: write_utf(c, "Invalid choice.");
        }
    }
    close_sock(c); close_sock(srv);
}
