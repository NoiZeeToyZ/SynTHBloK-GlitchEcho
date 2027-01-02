#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>

namespace calc {

#ifdef _WIN32
inline double grow(double x) {
    const double y = x * 1.4426950408889634;
    const int n = (int)(y + (y < 0.0 ? -0.5 : 0.5));
    const double r = x - n * 0.6931471805599453;
    const double p = 1.0 + r * (1.0 + r * (0.5 + r * (1.0 / 6 + r * (1.0 / 24 + r * (1.0 / 120 + r * (1.0 / 720 + r * (1.0 / 5040 + r * (1.0 / 40320))))))));
    const int64_t b = (int64_t)(n + 1023) << 52;
    double s;
    std::memcpy(&s, &b, 8);
    return p * s;
}
inline double ln(double x) {
    int64_t b;
    std::memcpy(&b, &x, 8);
    int e = (int)((b >> 52) & 2047) - 1023;
    b = (b & 0xfffffffffffffLL) | 0x3ff0000000000000LL;
    double m;
    std::memcpy(&m, &b, 8);
    if (m > 1.4142135623730951) { m *= 0.5; e++; }
    const double s = (m - 1.0) / (m + 1.0), q = s * s;
    return 2.0 * s * (1.0 + q * (1.0 / 3 + q * (1.0 / 5 + q * (1.0 / 7 + q * (1.0 / 9 + q * (1.0 / 11)))))) + e * 0.6931471805599453;
}
inline float exp(float x) {
    if (x < -87.3f) return 0.f;
    if (!(x < 88.f)) return std::exp(x);
    return (float)grow(x);
}
inline float exp2(float x) {
    if (!(x > -125.f && x < 127.f)) return std::exp2(x);
    return (float)grow(x * 0.6931471805599453);
}
inline float pow(float a, float x) {
    if (!(a > 1e-30f && a < 1e30f)) return std::pow(a, x);
    const double y = x * (__builtin_constant_p(a) ? __builtin_log((double)a) : ln(a));
    if (!(y > -87.0 && y < 88.0)) return std::pow(a, x);
    return (float)grow(y);
}
inline float tanh(float x) {
    const float a = std::fabs(x);
    if (!(a < 9.f)) return x != x ? x : x > 0.f ? 1.f : -1.f;
    if (a < 0.03f) { const double q = (double)x * x; return (float)(x * (1.0 - q * (1.0 / 3 - q * (2.0 / 15)))); }
    const double t = grow(2.0 * a);
    const float y = (float)((t - 1.0) / (t + 1.0));
    return x < 0.f ? -y : y;
}
inline double wave(double x) {
    const double y = x * 0.3183098861837907;
    const int64_t n = (int64_t)(y + (y < 0.0 ? -0.5 : 0.5));
    const double r = x - n * 3.141592653589793, q = r * r;
    const double s = r * (1.0 - q * (1.0 / 6 - q * (1.0 / 120 - q * (1.0 / 5040 - q * (1.0 / 362880 - q * (1.0 / 39916800 - q * (1.0 / 6227020800.0)))))));
    return n & 1 ? -s : s;
}
inline float sin(float x) { return std::fabs(x) < 1e6f ? (float)wave(x) : std::sin(x); }
inline float cos(float x) { return std::fabs(x) < 1e6f ? (float)wave(x + 1.5707963267948966) : std::cos(x); }
inline float tan(float x) { return std::fabs(x) < 1e6f ? (float)(wave(x) / wave(x + 1.5707963267948966)) : std::tan(x); }
inline float log(float x) { return x > 1e-30f && x < 1e30f ? (float)ln(x) : std::log(x); }
inline float log10(float x) { return x > 1e-30f && x < 1e30f ? (float)(ln(x) * 0.4342944819032518) : std::log10(x); }
#else
inline float exp(float x) { return std::exp(x); }
inline float exp2(float x) { return std::exp2(x); }
inline float pow(float a, float x) { return std::pow(a, x); }
inline float tanh(float x) { return std::tanh(x); }
inline float sin(float x) { return std::sin(x); }
inline float cos(float x) { return std::cos(x); }
inline float tan(float x) { return std::tan(x); }
inline float log(float x) { return std::log(x); }
inline float log10(float x) { return std::log10(x); }
#endif

struct Keep {
    float in = NAN, out = 0.f;
    template <typename F> float operator()(float x, F f) { if (!(x == in)) { in = x; out = f(x); } return out; }
};
template <int N> struct Keeps {
    Keep k[N];
    float sr = 0.f;
    void rate(float r) { if (r != sr) { sr = r; for (Keep& q : k) q.in = NAN; } }
    Keep& operator[](int i) { return k[i]; }
};

}

namespace {

struct M8Memo {
    float in = -1e30f, sr = 0.f, out = 0.f;
    template <class F> float get(float x, float sampleRate, F f) {
        if (x != in || sampleRate != sr) { in = x; sr = sampleRate; out = f(x); }
        return out;
    }
};

}
