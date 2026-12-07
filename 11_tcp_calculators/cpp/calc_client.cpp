// TCP calculator CLIENT with a menu: 1 = arithmetic (part a), 2 = trigonometry (part b), 0 = exit.
// Usage: ./calc_client [serverIP=127.0.0.1] [port=5100]
#include "net_compat.h"
using namespace std;
static string trim(const string& s) { size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n"); return a == string::npos ? "" : s.substr(a, b - a + 1); }
static string ask(const string& p) { cout << p; string s; getline(cin, s); return trim(s); }
int main(int argc, char** argv) {
    string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int port  = argc > 2 ? atoi(argv[2]) : 5100;
    sock_t c = tcp_connect(ip, port);
    cout << "Connected to " << ip << ":" << port << endl;
    while (true) {
        cout << "\n1) Arithmetic  2) Trigonometry  0) Exit : ";
        string ch; if (!getline(cin, ch)) break; ch = trim(ch);
        if (ch == "0") { send_line(c, "EXIT"); break; }
        string req;
        if (ch == "1") {
            string op = ask("Operation (ADD SUB MUL DIV MOD POW): ");
            string x = ask("First number : "), y = ask("Second number: ");
            req = op + " " + x + " " + y;
        } else if (ch == "2") {
            string f = ask("Function (SIN COS TAN ASIN ACOS ATAN): ");
            string x = ask("Value (degrees for SIN/COS/TAN): ");
            req = f + " " + x;
        } else { cout << "Invalid choice." << endl; continue; }
        send_line(c, req);
        string reply; recv_line(c, reply);
        cout << "Server replied: " << reply << endl;
    }
    cout << "Disconnected." << endl;
    close_sock(c);
}
