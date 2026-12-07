// jstr.h - prints a double exactly like Java's String.valueOf(double) / Double.toString  (5.0, 0.5, 1.0E7, 1.234E-5 ...)
#pragma once
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cmath>
inline std::string jstr(double x) {
    if (std::isnan(x)) return "NaN";
    if (std::isinf(x)) return x < 0 ? "-Infinity" : "Infinity";
    if (x == 0) return std::signbit(x) ? "-0.0" : "0.0";
    std::string sign = x < 0 ? "-" : ""; double ax = std::fabs(x);
    char buf[64]; int p = 1;
    for (; p <= 17; p++) { snprintf(buf, sizeof buf, "%.*e", p - 1, ax); if (strtod(buf, nullptr) == ax) break; }   // shortest round-trip
    std::string t(buf); size_t e = t.find('e');
    int e10 = atoi(t.c_str() + e + 1);
    std::string digits; for (size_t i = 0; i < e; i++) if (t[i] != '.') digits += t[i];
    while (digits.size() > 1 && digits.back() == '0') digits.pop_back();
    if (ax >= 1e-3 && ax < 1e7) {
        if (e10 >= 0) {
            std::string ip = digits.substr(0, std::min<size_t>(digits.size(), e10 + 1));
            while ((int)ip.size() < e10 + 1) ip += '0';
            std::string fp = digits.size() > (size_t)e10 + 1 ? digits.substr(e10 + 1) : "0";
            return sign + ip + "." + fp;
        }
        return sign + "0." + std::string(-e10 - 1, '0') + digits;
    }
    return sign + digits.substr(0, 1) + "." + (digits.size() > 1 ? digits.substr(1) : "0") + "E" + std::to_string(e10);
}
