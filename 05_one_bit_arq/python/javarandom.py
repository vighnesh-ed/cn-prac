"""java.util.Random clone (48-bit LCG) so Python gives the SAME simulated losses as the Java/C++ programs for the same seed."""
class JavaRandom:
    def __init__(self, seed):
        self.seed = (seed ^ 0x5DEECE66D) & ((1 << 48) - 1)

    def _next(self, bits):
        self.seed = (self.seed * 0x5DEECE66D + 0xB) & ((1 << 48) - 1)
        r = self.seed >> (48 - bits)
        return r - (1 << bits) if r >= (1 << (bits - 1)) and bits == 32 else r

    def next_int(self, bound):
        r = self._next(31); m = bound - 1
        if bound & m == 0:
            return (bound * r) >> 31
        u = r
        while True:
            r = u % bound
            if u - r + m < (1 << 31):        # no 32-bit overflow -> accept
                return r
            u = self._next(31)
