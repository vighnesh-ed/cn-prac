// java.util.Random clone (48-bit LCG) so C++ gives the SAME simulated losses as the Java programs for the same seed.
#pragma once
#include <cstdint>
struct JavaRandom {
    int64_t seed;
    explicit JavaRandom(int64_t s) { seed = (s ^ 0x5DEECE66DLL) & ((1LL << 48) - 1); }
    int next(int bits) {
        seed = (seed * 0x5DEECE66DLL + 0xBLL) & ((1LL << 48) - 1);
        return (int)(int32_t)(uint32_t)(seed >> (48 - bits));
    }
    int nextInt(int bound) {
        int r = next(31), m = bound - 1;
        if ((bound & m) == 0) return (int)(((int64_t)bound * (int64_t)r) >> 31);
        for (int u = r; (int)((uint32_t)u - (uint32_t)(r = u % bound) + (uint32_t)m) < 0; u = next(31)) ;
        return r;
    }
};
