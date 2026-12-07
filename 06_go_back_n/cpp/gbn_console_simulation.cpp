// Go-Back-N console simulation (no network).  Same prompts/output as GoBackN_console_simulation.java
#include <iostream>
#include <algorithm>
using namespace std;
int main() {
    int n, windowSize, lostFrame;
    cout << "Enter number of frames: ";            cin >> n;
    cout << "Enter window size: ";                 cin >> windowSize;
    cout << "Enter frame number to simulate loss: "; cin >> lostFrame;
    int base = 0;
    cout << "\n--- Go-Back-N Simulation ---" << endl;
    while (base < n) {
        int end = min(base + windowSize, n);
        cout << "\nSending window:" << endl;
        for (int i = base; i < end; i++) {
            cout << "Sending Frame " << i << endl;
            if (i == lostFrame) cout << "Frame " << i << " LOST!" << endl;
            else if (i > lostFrame && lostFrame >= base)
                cout << "Frame " << i << " received but discarded (waiting for Frame " << lostFrame << ")" << endl;
            else cout << "ACK " << i << " received" << endl;
        }
        if (lostFrame >= base && lostFrame < end) {
            cout << "\nTimeout for Frame " << lostFrame << endl;
            cout << "Go-Back-N: Retransmitting from Frame " << lostFrame << endl;
            for (int i = lostFrame; i < end; i++) {
                cout << "Retransmitting Frame " << i << endl;
                cout << "ACK " << i << " received" << endl;
            }
            base = end; lostFrame = -1;
        } else base = end;
    }
    cout << "\nAll frames transmitted successfully." << endl;
}
