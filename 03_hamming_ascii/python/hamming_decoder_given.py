"""Hamming decoder / corrector for a received code word. Same prompts and output as hamming_decoder_given.cpp.
Bits are typed with spaces, e.g. for n=11:  1 0 0 1 0 0 1 0 1 0 0   (position 1 = rightmost bit)"""
import sys

tokens = sys.stdin.read().split()          # the C++ program reads with cin >>, so tokens may be on any line
pos_t = 0
def nxt():
    global pos_t
    v = int(tokens[pos_t]); pos_t += 1; return v

print("Enter number of bits : ", end=""); n = nxt()
print("Enter the bits: ", end="")
bits = [0] * (n + 2)
for i in range(1, n + 1): bits[i] = nxt()

parity = []
p = 1
while p <= n:
    parr = 0
    for i in range(1, n + 1):
        pos = n - i + 1                    # position counted from the right
        if pos & p: parr ^= bits[i]
    parity.append(parr); p *= 2
print("".join(str(x) for x in reversed(parity)), end="")
binary = sum(1 << i for i, x in enumerate(parity) if x)
print()
print("Error Position from the right=", binary)
index = n - binary + 1
print("Error is at bit", index, "from Left")
if 1 <= index <= n: bits[index] ^= 1
print("Corrected Hamming Code : " + "".join(f"{bits[i]} " for i in range(1, n + 1)))
