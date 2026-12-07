#include <cstdio>
#include <cstdint>
#include <string>
using namespace std;
uint32_t crc32(const string &s) {
    uint32_t crc = 0xFFFFFFFF;
    for (unsigned char c : s) {
        crc ^= c;
        for (int k = 0; k < 8; k++)
            crc = (crc & 1) ? (crc >> 1) ^ 0xEDB88320 : (crc >> 1);
    }
    return ~crc;
}
int main() { string m = "123456789"; printf("CRC-32(\"%s\") = 0x%08X\n", m.c_str(), crc32(m)); }
