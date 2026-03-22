#include "random.hpp"

inline void Random::Seed::Set(uint32_t s)
{
    s_state = s;
}

inline uint32_t Random::Impl::GenerateRandomNumber()
{
    const uint64_t p = (uint64_t)Seed::s_state * 48271;
    const uint32_t x = (p & Seed::M) + (p >> 31);
    return Seed::s_state = ((x & Seed::M) + (x >> 31));
}

template <typename T>
inline T Random::Impl::Next(const T& lo, const T& hi)
{
    return (hi - lo) * (static_cast<float>(GenerateRandomNumber()) / Seed::F) + lo;
}

template <typename T>
inline T Random::Next(const T& lo, const T& hi)
{
    return Random::Impl::Next(lo, hi);
}

template <typename T>
inline decltype(auto) Random::FromContainer(T& x)
{
    return FromContainer(static_cast<T&&>(x));
}

template <typename T>
inline auto Random::FromContainer(T&& x)
{
    return x[Next(0ull, x.size())];
}