"""CRC helper: modulo-2 (XOR) long division on bit strings (same as CRC.java / crc.h)."""

def remainder(bits, divisor):
    t = list(bits); dl = len(divisor)
    for i in range(len(t) - dl + 1):
        if t[i] == "1":
            for j in range(dl):
                t[i + j] = "0" if t[i + j] == divisor[j] else "1"
    return "".join(t[len(t) - (dl - 1):])

def crc_of(data, divisor):                 # append r zeros, divide, return r-bit CRC
    return remainder(data + "0" * (len(divisor) - 1), divisor)

def ok(frame, divisor):                    # receiver check: remainder must be all zeros
    return set(remainder(frame, divisor)) <= {"0"}

def to_bits(s):
    return "".join(format(b, "08b") for b in s.encode("latin-1"))

def to_text(bits):
    return "".join(chr(int(bits[i:i + 8], 2)) for i in range(0, len(bits) - 7, 8))
