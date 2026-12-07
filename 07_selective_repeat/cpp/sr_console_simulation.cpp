// Selective Repeat console simulation (no network). Same prompts/output as SelectiveRepeat_console_simulation.java
#include <iostream>
#include <algorithm>
using namespace std;
int main() {
    int n, windowSize, lostFrame;
    cout << "Enter number of frames: ";            cin >> n;
    cout << "Enter window size: ";                 cin >> windowSize;
    cout << "Enter frame number to simulate loss: "; cin >> lostFrame;
    int base = 0;
    cout << "\n--- Selective Repeat Simulation ---" << endl;
    while (base < n) {
        int end = min(base + windowSize, n);
        cout << "\nSending window:" << endl;
        for (int i = base; i < end; i++) {
            cout << "Sending Frame " << i << endl;
            if (i == lostFrame) cout << "Frame " << i << " LOST!" << endl;
            else { cout << "Frame " << i << " received and buffered" << endl; cout << "ACK " << i << " received" << endl; }
        }
        if (lostFrame >= base && lostFrame < end) {
            cout << "\nTimeout for Frame " << lostFrame << endl;
            cout << "Selective Repeat: Retransmitting ONLY Frame " << lostFrame << endl;
            cout << "Retransmitting Frame " << lostFrame << endl;
            cout << "ACK " << lostFrame << " received" << endl;
            lostFrame = -1;
        }
        base = end;
    }
    cout << "\nAll frames transmitted successfully." << endl;
}
