#include <iostream>
using namespace std;
// Hamming(11,7) for one 7-bit ASCII character.
// Position 1 is the RIGHTMOST bit (same numbering as your hamming.cpp decoder).
// Parity bits sit at positions 1, 2, 4, 8.  Even parity.
int main() {
    char ch;
    cout << "Enter one ASCII character: ";
    cin >> ch;

    // 1. number of parity bits: smallest r with 2^r >= m + r + 1
    int m = 7, r = 0;
    while ((1 << r) < m + r + 1) r++;          // r = 4
    int n = m + r;                             // 11 bits in the codeword

    // 2. place data bits (LSB first) into the positions that are NOT powers of 2
    int code[32] = {0};
    int d = 0;                                 // d-th bit of the character, 0 = LSB
    for (int pos = 1; pos <= n; pos++)
        if (pos & (pos - 1))                   // true when pos is not a power of 2
            code[pos] = (ch >> d++) & 1;

    // 3. each parity bit makes its group have an even number of 1s
    for (int i = 0; i < r; i++) {
        int p = 1 << i, x = 0;
        for (int pos = 1; pos <= n; pos++)
            if ((pos & p) && pos != p) x ^= code[pos];
        code[p] = x;
    }

    cout << "Hamming code sent     : ";
    for (int pos = n; pos >= 1; pos--) cout << code[pos];
    cout << endl;

    // 4. the channel flips one bit (0 = no error). Position counted from the RIGHT.
    int e;
    cout << "Flip which position (0 = none): ";
    cin >> e;
    if (e >= 1 && e <= n) code[e] ^= 1;

    cout << "Hamming code received : ";
    for (int pos = n; pos >= 1; pos--) cout << code[pos];
    cout << endl;

    // 5. receiver: recompute every group; the failed groups spell the error position
    int syndrome = 0;
    for (int i = 0; i < r; i++) {
        int p = 1 << i, x = 0;
        for (int pos = 1; pos <= n; pos++)
            if (pos & p) x ^= code[pos];
        if (x) syndrome |= p;
    }
    if (syndrome == 0) cout << "Syndrome = 0 -> no error" << endl;
    else {
        cout << "Syndrome = " << syndrome << " -> error at position " << syndrome << " from the right" << endl;
        code[syndrome] ^= 1;
    }

    // 6. read the data bits back (LSB first) -> character
    int value = 0, k = 0;
    for (int pos = 1; pos <= n; pos++)
        if (pos & (pos - 1)) value |= code[pos] << k++;
    cout << "Recovered character   : " << (char)value << endl;
    return 0;
}
