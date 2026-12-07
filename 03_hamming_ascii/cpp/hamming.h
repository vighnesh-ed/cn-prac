// Hamming code helper (positions numbered from the RIGHT, parity at 1,2,4,8...). Same as Hamming.java / hamming.py
#pragma once
#include <string>
#include <vector>
inline int parity_bits(int m) { int r = 0; while ((1 << r) < m + r + 1) r++; return r; }   // 2^r >= m + r + 1

inline std::string hamming_encode(int ch, int m = 8) {
    int r = parity_bits(m), n = m + r;
    std::vector<int> code(n + 1, 0);
    int d = 0;
    for (int pos = 1; pos <= n; pos++)
        if (pos & (pos - 1)) code[pos] = (ch >> d++) & 1;               // not a power of two -> data bit
    for (int p = 0; p < r; p++) {
        int par = 0;
        for (int pos = 1; pos <= n; pos++) if ((pos & (1 << p)) && pos != (1 << p)) par ^= code[pos];
        code[1 << p] = par;                                              // even parity
    }
    std::string s;
    for (int pos = n; pos >= 1; pos--) s += char('0' + code[pos]);       // leftmost char = highest position
    return s;
}

// returns decoded char; errPos receives the syndrome (0 = no error)
inline int hamming_decode(const std::string& cw, int m, int& errPos) {
    int r = parity_bits(m), n = m + r;
    std::vector<int> code(n + 1, 0);
    for (int pos = 1; pos <= n; pos++) code[pos] = cw[n - pos] - '0';
    int syndrome = 0;
    for (int p = 0; p < r; p++) {
        int par = 0;
        for (int pos = 1; pos <= n; pos++) if (pos & (1 << p)) par ^= code[pos];
        if (par) syndrome |= (1 << p);                                   // syndrome = position of the wrong bit
    }
    if (syndrome > 0 && syndrome <= n) code[syndrome] ^= 1;
    int ch = 0, d = 0;
    for (int pos = 1; pos <= n; pos++) if (pos & (pos - 1)) ch |= code[pos] << d++;
    errPos = syndrome;
    return ch;
}
