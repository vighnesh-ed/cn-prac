"""jstream.py - read/write exactly what Java's DataInputStream / DataOutputStream use, over a normal Python socket.
   writeInt = 4 bytes big-endian, writeLong = 8, writeDouble = IEEE-754 8 bytes, writeUTF = 2-byte length + bytes.
   jstr(x) prints a float like Java's String.valueOf(double)."""
import struct
from decimal import Decimal


class JStream:
    def __init__(self, sock):
        self.s = sock

    def read_exact(self, n):
        buf = b""
        while len(buf) < n:
            chunk = self.s.recv(n - len(buf))
            if not chunk:
                raise EOFError("connection closed")
            buf += chunk
        return buf

    def read_int(self):    return struct.unpack(">i", self.read_exact(4))[0]
    def read_long(self):   return struct.unpack(">q", self.read_exact(8))[0]
    def read_double(self): return struct.unpack(">d", self.read_exact(8))[0]
    def read_utf(self):
        n = struct.unpack(">H", self.read_exact(2))[0]
        return self.read_exact(n).decode("utf-8") if n else ""

    def write_int(self, v):    self.s.sendall(struct.pack(">i", v))
    def write_long(self, v):   self.s.sendall(struct.pack(">q", v))
    def write_double(self, v): self.s.sendall(struct.pack(">d", v))
    def write_utf(self, t):
        b = t.encode("utf-8"); self.s.sendall(struct.pack(">H", len(b)) + b)
    def write_bytes(self, b):  self.s.sendall(b)


def jstr(x):
    """Java Double.toString"""
    if x != x: return "NaN"
    if x in (float("inf"), float("-inf")): return "Infinity" if x > 0 else "-Infinity"
    if x == 0: return "-0.0" if str(x).startswith("-") else "0.0"
    sign = "-" if x < 0 else ""; ax = abs(x)
    t = Decimal(repr(ax)).as_tuple()
    digits = "".join(map(str, t.digits)); e10 = t.exponent + len(digits) - 1
    digits = digits.rstrip("0") or "0"
    if 1e-3 <= ax < 1e7:
        if e10 >= 0:
            ip = digits[:e10 + 1].ljust(e10 + 1, "0"); fp = digits[e10 + 1:] or "0"
            return f"{sign}{ip}.{fp}"
        return f"{sign}0." + "0" * (-e10 - 1) + digits
    return f"{sign}{digits[0]}.{digits[1:] or '0'}E{e10}"
