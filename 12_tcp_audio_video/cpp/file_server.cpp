// TCP file RECEIVER (server). Works for ANY file type: audio, video, text, image...
// Protocol: client sends  file name (UTF) -> file size (long) -> raw bytes.  Server replies "OK <bytes>".
// Usage: ./file_server [port=5200]      Saved into ./received/     (wire format identical to FileServer.java)
#include "net_compat.h"
#include <fstream>
#include <algorithm>
#ifdef _WIN32
  #include <direct.h>
  #define MKDIR(d) _mkdir(d)
#else
  #include <sys/stat.h>
  #define MKDIR(d) mkdir(d, 0755)
#endif
using namespace std;
int main(int argc, char** argv) {
    int port = argc > 1 ? atoi(argv[1]) : 5200;
    MKDIR("received");
    sock_t srv = tcp_listen(port);
    cout << "File server listening on TCP " << port << endl;
    while (true) {
        sockaddr_in peer; sock_t c = tcp_accept(srv, &peer);
        string name; int64_t size;
        if (!read_utf(c, name) || !read_long(c, size)) { close_sock(c); continue; }
        size_t sl = name.find_last_of("/\\"); if (sl != string::npos) name = name.substr(sl + 1);   // strip any path (safety)
        string who = addr_str(peer); who = who.substr(0, who.find(':'));
        cout << "Receiving " << name << " (" << size << " bytes) from /" << who << endl;
        int64_t got = 0;
        {
            ofstream fo("received/received_" + name, ios::binary);
            char buf[4096];
            while (got < size) {
                int n = recv(c, buf, (int)min<int64_t>(sizeof buf, size - got), 0);
                if (n <= 0) break;
                fo.write(buf, n); got += n;
            }
        }
        cout << "Saved received/received_" << name << "  (" << got << " bytes)" << (got == size ? "  COMPLETE" : "  INCOMPLETE") << endl;
        write_utf(c, "OK " + to_string(got));
        close_sock(c);
    }
}
