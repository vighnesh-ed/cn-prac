// UDP peer-to-peer file transfer (port 5000, 1024-byte datagrams): 1 send, 2 receive, 3 exit.
// First datagram = file name, then the data; a datagram shorter than 1024 bytes = last one
// (an empty datagram is sent when the size is an exact multiple of 1024).  Same protocol as UDPFilePeer.java.
#include "net_compat.h"
#include <fstream>
#ifdef _WIN32
  #include <direct.h>
  #define MKDIR(d) _mkdir(d)
#else
  #include <sys/stat.h>
  #define MKDIR(d) mkdir(d, 0755)
#endif
using namespace std;
static const int PORT = 5000, BUFFER_SIZE = 1024;

static void send_file() {
    cout << "Enter receiver IP: "; string ip; getline(cin, ip);
    cout << "Enter file path: ";   string path; getline(cin, path);
    ifstream f(path, ios::binary);
    if (!f) { cout << "File not found!" << endl; return; }
    f.seekg(0, ios::end); int64_t size = f.tellg(); f.seekg(0);
    sock_t s = udp_socket(); sockaddr_in to = make_addr(ip, PORT);
    size_t sl = path.find_last_of("/\\"); string name = sl == string::npos ? path : path.substr(sl + 1);
    udp_send(s, name, to);
    cout << "Filename sent: " << name << endl;
    char buf[BUFFER_SIZE]; int packet = 0;
    while (f.read(buf, BUFFER_SIZE) || f.gcount() > 0) {
        int n = (int)f.gcount();
        udp_send(s, buf, n, to);
        packet++;
        cout << "Packet " << packet << " sent - " << n << " bytes" << endl;
    }
    if (size % BUFFER_SIZE == 0) udp_send(s, buf, 0, to);      // empty datagram = end marker
    close_sock(s);
    cout << "\nFile transfer completed.\nTotal packets sent: " << packet << endl;
}
static void receive_file() {
    sock_t s = udp_socket(PORT);
    cout << "\nWaiting for file...\nListening on UDP port " << PORT << endl;
    char buf[BUFFER_SIZE + 1];
    int n = udp_recv(s, buf, BUFFER_SIZE);
    string name(buf, n > 0 ? n : 0);
    cout << "Receiving: " << name << endl;
    MKDIR("received");
    string out = "received/received_" + name;
    ofstream fo(out, ios::binary);
    int packet = 0;
    while (true) {
        int len = udp_recv(s, buf, BUFFER_SIZE);
        if (len < 0) break;
        fo.write(buf, len); packet++;
        cout << "Packet " << packet << " received - " << len << " bytes" << endl;
        if (len < BUFFER_SIZE) break;                          // shorter than a full packet = the last one
    }
    fo.close(); close_sock(s);
    cout << "\nFile received successfully.\nSaved at: " << out << "\nTotal packets received: " << packet << endl;
}
int main() {
    while (true) {
        cout << "\n==============================\n UDP PEER-TO-PEER FILE APP\n==============================\n1. Send File\n2. Receive File\n3. Exit\nEnter choice: ";
        string line; if (!getline(cin, line)) break;
        int choice = atoi(line.c_str());
        if (choice == 1) send_file();
        else if (choice == 2) receive_file();
        else if (choice == 3) { cout << "Program terminated." << endl; break; }
        else cout << "Invalid choice." << endl;
    }
}
