#include <stdint.h>

#if defined(__arm__)

long long __aeabi_d2lz(double x) {
    union { double d; uint64_t u; } v;
    v.d = x;

    uint64_t sign = v.u >> 63;
    int exp = (int)((v.u >> 52) & 0x7ff) - 1023;
    uint64_t frac = v.u & 0x000fffffffffffffULL;

    if (exp < 0) return 0;
    if (exp >= 63)
        return sign ? (long long)0x8000000000000000ULL
                    : 0x7fffffffffffffffLL;

    uint64_t m = frac | (1ULL << 52);
    int shift = exp - 52;
    uint64_t mag = (shift >= 0) ? (m << shift) : (m >> -shift);

    return sign ? -(long long)mag : (long long)mag;
}

#endif
