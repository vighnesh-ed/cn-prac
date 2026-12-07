// TCP menu CLIENT.   ./tcp_client [serverIP=127.0.0.1] [port=5000]
// (Java version has the IP as a constant; here it is a command-line argument, so no recompiling for two laptops.)
#include "net_compat.h"
#include "jstr.h"
#include <fstream>
#include <sstream>
using namespace std;

static string ask(const string& prompt) { cout << prompt; string s; getline(cin, s); return s; }

int main(int argc, char** argv) {
    string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int port  = argc > 2 ? atoi(argv[2]) : 5000;
    cout << "===== TCP CLIENT =====" << endl;
    sock_t c = tcp_connect(ip, port);
    cout << "Connected to server." << endl;
    bool running = true;
    while (running) {
        cout << "\n===== TCP PRACTICAL MENU =====\n1. Say Hello\n2. File Transfer\n3. Arithmetic Calculator\n4. Trigonometry Calculator\n5. Exit" << endl;
        string line = ask("Enter your choice: ");
        if (!cin) break;
        int choice = atoi(line.c_str());
        write_int(c, choice);
        string reply;
        switch (choice) {
            case 1: {
                string m = ask("Enter message: ");
                write_utf(c, m); read_utf(c, reply); cout << "Server: " << reply << endl; break;
            }
            case 2: {
                string path = ask("Enter file path: ");
                ifstream f(path, ios::binary);
                if (!f) {
                    cout << "File not found." << endl;
                    write_utf(c, "none"); write_long(c, 0);             // keep the protocol in step: name + size 0
                    read_utf(c, reply); cout << "Server: " << reply << endl; break;
                }
                f.seekg(0, ios::end); int64_t size = f.tellg(); f.seekg(0);
                size_t slash = path.find_last_of("/\\");
                write_utf(c, slash == string::npos ? path : path.substr(slash + 1)); write_long(c, size);
                char buf[4096];
                while (f.read(buf, sizeof buf) || f.gcount() > 0) send_all(c, buf, (size_t)f.gcount());
                cout << "File sent successfully." << endl;
                read_utf(c, reply); cout << "Server: " << reply << endl; break;
            }
            case 3: {
                double a = atof(ask("Enter first number: ").c_str());
                double b = atof(ask("Enter second number: ").c_str());
                string op = ask("Enter operator (+, -, *, /): ");
                write_double(c, a); write_double(c, b); write_utf(c, op);
                read_utf(c, reply); cout << "Server: " << reply << endl; break;
            }
            case 4: {
                string fn = ask("Enter function (sin/cos/tan): ");
                double ang = atof(ask("Enter angle in degrees: ").c_str());
                write_utf(c, fn); write_double(c, ang);
                read_utf(c, reply); cout << "Server: " << reply << endl; break;
            }
            case 5: read_utf(c, reply); cout << reply << endl; running = false; break;
            default: read_utf(c, reply); cout << reply << endl;
        }
    }
    close_sock(c);
}
