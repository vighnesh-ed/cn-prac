// CRC helper: modulo-2 (XOR) long division on bit strings (same as CRC.java / crc.py)
#pragma once
#include <string>
inline std::string crc_remainder(std::string t, const std::string& divisor) {
    int dl = (int)divisor.size();
    for (int i = 0; i + dl <= (int)t.size(); i++)
        if (t[i] == '1')
            for (int j = 0; j < dl; j++) t[i + j] = (t[i + j] == divisor[j]) ? '0' : '1';
    return t.substr(t.size() - (dl - 1));
}
inline std::string crc_of(const std::string& data, const std::string& divisor) {   // append r zeros, divide
    return crc_remainder(data + std::string(divisor.size() - 1, '0'), divisor);
}
inline bool crc_ok(const std::string& frame, const std::string& divisor) {           // remainder must be all zeros
    return crc_remainder(frame, divisor).find('1') == std::string::npos;
}
inline std::string crc_to_bits(const std::string& s) {
    std::string out;
    for (unsigned char c : s) for (int b = 7; b >= 0; b--) out += ((c >> b) & 1) ? '1' : '0';
    return out;
}
inline std::string crc_to_text(const std::string& bits) {
    std::string out;
    for (size_t i = 0; i + 8 <= bits.size(); i += 8) out += (char)std::stoi(bits.substr(i, 8), nullptr, 2);
    return out;
}
