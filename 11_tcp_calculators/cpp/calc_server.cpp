// TCP calculator SERVER. One request per line:
//   arithmetic :  ADD 12 5 | SUB 12 5 | MUL 12 5 | DIV 12 5 | MOD 12 5 | POW 2 10
//   trigonometry: SIN 30 | COS 60 | TAN 45 | ASIN 0.5 | ACOS 0.5 | ATAN 1      (angles in DEGREES)
// Usage: ./calc_server [port=5100]     (same protocol as CalcServer.java)
#include "net_compat.h"
#include "jstr.h"
#include <cmath>
#include <algorithm>
#include <sstream>
using namespace std;

static bool parse_num(const string& t, double& v) {
    char* end = nullptr; v = strtod(t.c_str(), &end);
    return !t.empty() && end && *end == '\0';
}
static string compute(const string& line) {
    istringstream iss(line); vector<string> t; string w;
    while (iss >> w) t.push_back(w);
    if (t.size() < 2) return "ERROR: use  OP number [number]";
    string op = t[0]; transform(op.begin(), op.end(), op.begin(), ::toupper);
    double a, b = 0;
    if (!parse_num(t[1], a)) return "ERROR: use  OP number [number]";
    if (t.size() > 2 && !parse_num(t[2], b)) return "ERROR: use  OP number [number]";
    const double D2R = 0.017453292519943295, R2D = 57.29577951308232;
    double r;
    if (op == "ADD") r = a + b;
    else if (op == "SUB") r = a - b;
    else if (op == "MUL") r = a * b;
    else if (op == "DIV") { if (b == 0) return "ERROR: division by zero"; r = a / b; }
    else if (op == "MOD") { if (b == 0) return "ERROR: division by zero"; r = fmod(a, b); }
    else if (op == "POW") r = pow(a, b);
    else if (op == "SIN") r = sin(a * D2R);
    else if (op == "COS") r = cos(a * D2R);
    else if (op == "TAN") { if (fabs(fmod(a, 180)) == 90) return "ERROR: tan undefined"; r = tan(a * D2R); }
    else if (op == "ASIN") r = asin(a) * R2D;
    else if (op == "ACOS") r = acos(a) * R2D;
    else if (op == "ATAN") r = atan(a) * R2D;
    else return "ERROR: unknown operation " + op;
    if (isnan(r)) return "ERROR: invalid input";
    if (fabs(r) < 1e12) r = floor(r * 1e6 + 0.5) / 1e6;                  // 6 decimals (also turns 6.1E-17 into 0)
    if (r == floor(r) && fabs(r) < 1e15) return to_string((long long)r);
    return jstr(r);
}
int main(int argc, char** argv) {
    int port = argc > 1 ? atoi(argv[1]) : 5100;
    sock_t srv = tcp_listen(port);
    cout << "Calculator server listening on TCP " << port << endl;
    while (true) {
        sockaddr_in peer; sock_t c = tcp_accept(srv, &peer);
        string who = addr_str(peer); who = who.substr(0, who.find(':'));
        cout << "Client connected: /" << who << endl;
        string line;
        while (recv_line(c, line)) {
            string up = line; transform(up.begin(), up.end(), up.begin(), ::toupper);
            if (up == "EXIT") break;
            string reply = compute(line);
            cout << "Request: " << line << "  ->  " << reply << endl;
            send_line(c, reply);
        }
        cout << "Client disconnected." << endl;
        close_sock(c);
    }
}
