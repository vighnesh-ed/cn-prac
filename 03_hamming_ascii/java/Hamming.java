// Hamming code helper. Positions are numbered 1,2,3,... from the RIGHT (same as hamming_encoder_decoder.cpp).
// Parity bits sit at positions 1,2,4,8,... ; data bits fill the remaining positions (LSB of the character first).
public class Hamming {
    static int parityBits(int m) { int r = 0; while ((1 << r) < m + r + 1) r++; return r; }   // 2^r >= m + r + 1

    static String encode(int ch, int m) {
        int r = parityBits(m), n = m + r;
        int[] code = new int[n + 1];                                 // code[1..n]
        int d = 0;
        for (int pos = 1; pos <= n; pos++)
            if ((pos & (pos - 1)) != 0) code[pos] = (ch >> d++) & 1; // not a power of two -> data bit
        for (int p = 0; p < r; p++) {                                // parity bit at position 2^p covers every position having that bit set
            int par = 0;
            for (int pos = 1; pos <= n; pos++) if ((pos & (1 << p)) != 0 && pos != (1 << p)) par ^= code[pos];
            code[1 << p] = par;                                      // even parity
        }
        StringBuilder sb = new StringBuilder();
        for (int pos = n; pos >= 1; pos--) sb.append(code[pos]);     // leftmost char = highest position
        return sb.toString();
    }

    // returns {decodedChar, errorPosition (0 = none)}
    static int[] decode(String cw, int m) {
        int r = parityBits(m), n = m + r;
        int[] code = new int[n + 1];
        for (int pos = 1; pos <= n; pos++) code[pos] = cw.charAt(n - pos) - '0';
        int syndrome = 0;
        for (int p = 0; p < r; p++) {
            int par = 0;
            for (int pos = 1; pos <= n; pos++) if ((pos & (1 << p)) != 0) par ^= code[pos];
            if (par != 0) syndrome |= (1 << p);                      // syndrome value = position of the wrong bit
        }
        if (syndrome != 0 && syndrome <= n) code[syndrome] ^= 1;     // correct it
        int ch = 0, d = 0;
        for (int pos = 1; pos <= n; pos++) if ((pos & (pos - 1)) != 0) ch |= code[pos] << d++;
        return new int[]{ch, syndrome};
    }
}
