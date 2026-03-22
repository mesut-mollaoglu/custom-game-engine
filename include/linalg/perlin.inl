#include "perlin.hpp"

template <typename T>
inline constexpr T linalg::Gradient(uint8_t hash, const T& x)
{
    return (hash & 1) ? x : -x;
}

template <typename T>
inline constexpr T linalg::Perlin(const T& x)
{
    const int32_t xi = (int32_t)x & 0xFF;
    const T xf = Fract(x);
    const T u = Fade(xf);
    const uint8_t a = perlinNoiseLUT[xi + 0];
    const uint8_t b = perlinNoiseLUT[xi + 1];
    return (Lerp(Gradient(a, xf), Gradient(b, xf - T(1)), u) + T(1)) / T(2);
}

template <typename T>
inline constexpr T linalg::Gradient(uint8_t hash, const T& x, const T& y)
{
    switch (hash & 7) 
    {
        case 0: return x + y;
        case 1: return x;
        case 2: return x - y;
        case 3: return -y;
        case 4: return -x - y;
        case 5: return -x;
        case 6: return -x + y;
        case 7: return y;
        default: return T(0);
    }
}

template <typename T>
inline constexpr T linalg::Perlin(const T& x, const T& y)
{
    const int32_t xi = (int32_t)x & 0xFF;
    const int32_t yi = (int32_t)y & 0xFF;
    const T xf = Fract(x);
    const T yf = Fract(y);
    const T u = Fade(xf);
    const T v = Fade(yf);
    const uint8_t aa = perlinNoiseLUT[perlinNoiseLUT[xi + 0] + yi + 0];
    const uint8_t ab = perlinNoiseLUT[perlinNoiseLUT[xi + 0] + yi + 1];
    const uint8_t ba = perlinNoiseLUT[perlinNoiseLUT[xi + 1] + yi + 0];
    const uint8_t bb = perlinNoiseLUT[perlinNoiseLUT[xi + 1] + yi + 1];
    const T x1 = Lerp(Gradient(aa, xf, yf), Gradient(ba, xf - T(1), yf), u);
    const T x2 = Lerp(Gradient(ab, xf, yf - T(1)), Gradient(bb, xf - T(1), yf - T(1)), u);
    return (Lerp(x1, x2, v) + T(1)) / T(2);
}

template <typename T>
inline constexpr T linalg::Perlin(const Vector<T, 2>& lhs)
{
    return Perlin(lhs.x, lhs.y);
}

template <typename T>
inline constexpr T linalg::Gradient(uint8_t hash, const T& x, const T& y, const T& z)
{
    switch(hash & 15)
    {
        case 0: return x + y;
        case 1: return -x + y;
        case 2: return x - y;
        case 3: return -x - y;
        case 4: return x + z;
        case 5: return -x + z;
        case 6: return x - z;
        case 7: return -x - z;
        case 8: return y + z;
        case 9: return -y + z;
        case 10: return y - z;
        case 11: return -y - z;
        case 12: return y + x;
        case 13: return -y + z;
        case 14: return y - x;
        case 15: return -y - z;
        default: return T(0);
    }
}

template <typename T>
inline constexpr T linalg::Perlin(const T& x, const T& y, const T& z)
{
    const int32_t xi = (int32_t)x & 0xFF;
    const int32_t yi = (int32_t)y & 0xFF;
    const int32_t zi = (int32_t)z & 0xFF;
    const T xf = Fract(x);
    const T yf = Fract(y);
    const T zf = Fract(z);
    const T u = Fade(xf);
    const T v = Fade(yf);
    const T w = Fade(zf);
    const uint8_t aaa = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 0] + yi + 0] + zi + 0];
    const uint8_t aba = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 0] + yi + 1] + zi + 0];
    const uint8_t aab = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 0] + yi + 0] + zi + 1];
    const uint8_t abb = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 0] + yi + 1] + zi + 1];
    const uint8_t baa = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 1] + yi + 0] + zi + 0];
    const uint8_t bba = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 1] + yi + 1] + zi + 0];
    const uint8_t bab = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 1] + yi + 0] + zi + 1];
    const uint8_t bbb = perlinNoiseLUT[perlinNoiseLUT[perlinNoiseLUT[xi + 1] + yi + 1] + zi + 1];
    T x1, x2;
    x1 = Lerp(Gradient(aaa, xf, yf, zf), Gradient(baa, xf - T(1), yf, zf), u);
    x2 = Lerp(Gradient(aba, xf, yf - T(1), zf), Gradient(bba, xf - T(1), yf - T(1), zf), u);
    const T y1 = lerp(x1, x2, v);
    x1 = Lerp(Gradient(aab, xf, yf, zf - T(1)), Gradient(bab, xf - T(1), yf, zf - T(1)), u);
    x2 = Lerp(Gradient(abb, xf, yf - T(1), zf - T(1)), Gradient(bbb, xf - T(1), yf - T(1), zf - T(1)), u);
    const T y2 = Lerp(x1, x2, v);
    return (Lerp(y1, y2, w) + T(1)) / T(2);
}

template <typename T>
inline constexpr T linalg::Perlin(const Vector<T, 3>& lhs)
{
    return Perlin(lhs.x, lhs.y, lhs.z);
}
