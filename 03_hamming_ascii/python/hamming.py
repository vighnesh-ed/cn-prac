"""Hamming code helper. Positions are numbered 1,2,3,... from the RIGHT (same as the C++ and Java programs).
Parity bits sit at positions 1,2,4,8,...; data bits fill the other positions (LSB of the character first)."""

def parity_bits(m):
    r = 0
    while (1 << r) < m + r + 1:      # 2^r >= m + r + 1
        r += 1
    return r

def encode(ch, m=8):
    r = parity_bits(m); n = m + r
    code = [0] * (n + 1)             # code[1..n]
    d = 0
    for pos in range(1, n + 1):
        if pos & (pos - 1):          # not a power of two -> data bit
            code[pos] = (ch >> d) & 1; d += 1
    for p in range(r):
        par = 0
        for pos in range(1, n + 1):
            if pos & (1 << p) and pos != (1 << p): par ^= code[pos]
        code[1 << p] = par           # even parity
    return "".join(str(code[pos]) for pos in range(n, 0, -1))   # leftmost char = highest position

def decode(cw, m=8):
    """returns (char_code, error_position); error_position 0 = no error"""
    r = parity_bits(m); n = m + r
    code = [0] * (n + 1)
    for pos in range(1, n + 1): code[pos] = int(cw[n - pos])
    syndrome = 0
    for p in range(r):
        par = 0
        for pos in range(1, n + 1):
            if pos & (1 << p): par ^= code[pos]
        if par: syndrome |= (1 << p)         # syndrome = position of the wrong bit
    if 0 < syndrome <= n: code[syndrome] ^= 1
    ch, d = 0, 0
    for pos in range(1, n + 1):
        if pos & (pos - 1): ch |= code[pos] << d; d += 1
    return ch, syndrome
