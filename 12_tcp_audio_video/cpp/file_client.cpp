// TCP file SENDER (client).   Usage: ./file_client <file> [serverIP=127.0.0.1] [port=5200]
//   part (a) audio : ./file_client files/sample.wav     (or files/sample.mp3)
//   part (b) video : ./file_client files/sample.mp4
#include "net_compat.h"
#include <fstream>
using namespace std;
int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./file_client <file> [serverIP] [port]" << endl; return 0; }
    string path = argv[1], ip = argc > 2 ? argv[2] : "127.0.0.1";
    int port = argc > 3 ? atoi(argv[3]) : 5200;
    ifstream f(path, ios::binary);
    if (!f) { cout << "File not found: " << path << endl; return 0; }
    f.seekg(0, ios::end); int64_t size = f.tellg(); f.seekg(0);
    sock_t c = tcp_connect(ip, port);
    size_t sl = path.find_last_of("/\\");
    string name = sl == string::npos ? path : path.substr(sl + 1);
    write_utf(c, name); write_long(c, size);
    char buf[4096]; int64_t sent = 0;
    while (f.read(buf, sizeof buf) || f.gcount() > 0) { send_all(c, buf, (size_t)f.gcount()); sent += f.gcount(); }
    string reply; read_utf(c, reply);
    cout << "Sent " << name << " (" << sent << " bytes). Server says: " << reply << endl;
    close_sock(c);
}
