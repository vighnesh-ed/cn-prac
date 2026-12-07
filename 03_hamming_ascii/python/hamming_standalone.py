"""Hamming(11,7) for one 7-bit ASCII character - same prompts and output as hamming_encoder_decoder.cpp."""
ch = ord(input("Enter one ASCII character: ").strip()[0])
m = 7; r = 0
while (1 << r) < m + r + 1: r += 1
n = m + r
code = [0] * 32
d = 0
for pos in range(1, n + 1):
    if pos & (pos - 1):
        code[pos] = (ch >> d) & 1; d += 1
for i in range(r):
    p = 1 << i; x = 0
    for pos in range(1, n + 1):
        if (pos & p) and pos != p: x ^= code[pos]
    code[p] = x
print("Hamming code sent     : " + "".join(str(code[pos]) for pos in range(n, 0, -1)))
e = int(input("Flip which position (0 = none): "))
if 1 <= e <= n: code[e] ^= 1
print("Hamming code received : " + "".join(str(code[pos]) for pos in range(n, 0, -1)))
syndrome = 0
for i in range(r):
    p = 1 << i; x = 0
    for pos in range(1, n + 1):
        if pos & p: x ^= code[pos]
    if x: syndrome |= p
if syndrome == 0: print("Syndrome = 0 -> no error")
else:
    print(f"Syndrome = {syndrome} -> error at position {syndrome} from the right")
    code[syndrome] ^= 1
value, k = 0, 0
for pos in range(1, n + 1):
    if pos & (pos - 1): value |= code[pos] << k; k += 1
print("Recovered character   : " + chr(value))
