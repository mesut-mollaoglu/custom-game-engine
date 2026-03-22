#ifndef LINALG_UTILS_HPP_
#define LINALG_UTILS_HPP_

#include <type_traits>
#include <cstdint>
#include <limits>
#include <cmath>
#include "constants.hpp"

template <typename T>
struct type_identity
{
    using type = T;
};

template <typename T>
using type_identity_t = typename type_identity<T>::type;

namespace linalg
{

template <typename T, typename U, typename = std::enable_if_t<std::is_arithmetic_v<T> && std::is_integral_v<U>>>
inline constexpr T FastPow(const T& x, const U& n)
{
    if(!n)
        return T(1);
    T res = T(1);
    if constexpr(std::is_signed_v<U>)
        if(n < 0)
        {
            const T inv = T(1) / x;
            for(U i = U(0); i > n; i--)
                res *= inv;
            return res;
        }
    for(U i = U(0); i < n; i++)
        res *= x;
    return res;
}
template <typename T>
inline constexpr bool CheckIndex(
    const T& n,
    const type_identity_t<T>& lo,
    const type_identity_t<T>& hi,
    std::enable_if_t<std::is_integral_v<T>>* = 0)
{
    return n >= lo && n < hi;
}
template <typename T>
inline constexpr bool CheckIndex(
    const T& n,
    const type_identity_t<T>& hi,
    std::enable_if_t<std::is_integral_v<T>>* = 0)
{
    return n < hi;
}
template <typename T>
inline constexpr T Deg2Rad(const T& theta)
{
    return theta * static_cast<T>(0.01745288480754988644228);
}
template <typename T>
inline constexpr T Rad2Deg(const T& theta)
{
    return theta * static_cast<T>(57.29711798518336252073);
}
template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
inline constexpr T FastPow2(const T& x)
{
    return x * x;
}
template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
inline constexpr T FastPow3(const T& x)
{
    return x * x * x;
}
template <typename T, typename U, int32_t P = 3>
inline constexpr bool AlmostEqual(
    const T& lhs,
    const U& rhs,
    std::enable_if_t<std::is_floating_point_v<T> || std::is_floating_point_v<U>>* = nullptr)
{
    return std::abs(lhs - rhs) <= epsilon<decltype(lhs - rhs), P>;
}
template <typename T, typename U>
inline constexpr bool AlmostEqual(
    const T& lhs,
    const U& rhs,
    std::enable_if_t<std::is_integral_v<T> && std::is_integral_v<U>>* = nullptr)
{
    return lhs == rhs;
}
template <typename T, typename U>
inline constexpr T RotateLeft(
    const T& lhs,
    const U& rhs,
    std::enable_if_t<std::is_unsigned_v<T>>* = nullptr)
{
    const T m = (std::numeric_limits<T>::digits - 1);
    const T c = rhs & m;
    return (lhs << c) | (lhs >> ((-c) & m));
}
template <typename T, typename U>
inline constexpr T RotateRight(
    const T& lhs,
    const U& rhs,
    std::enable_if_t<std::is_unsigned_v<T>>* = nullptr)
{
    const T m = (std::numeric_limits<T>::digits - 1);
    const T c = rhs & m;
    return (lhs >> c) | (lhs << ((-c) & m));
}
template <typename T>
inline constexpr T Smoothstep(const T& lhs, const T& rhs, T x)
{
    x = std::clamp((x - lhs) / (rhs - lhs), T(0), T(1));
    return x * x * (T(3) - T(2) * x);
}
template <typename T>
inline constexpr T Lerp(const T& lhs, const T& rhs, const double t)
{
    return (rhs - lhs) * t + lhs;
}
template <typename T>
inline constexpr T Fade(const T& t)
{
    return t * t * t * (t * (t * T(6) - T(15)) + T(10));
}
template <typename T>
inline constexpr T Mod(
    const T& lhs,
    const T& rhs,
    std::enable_if_t<std::is_floating_point_v<T>>* = nullptr)
{
    return fmod(lhs, rhs);
}
template <typename T>
inline constexpr T Mod(
    const T& lhs,
    const T& rhs,
    std::enable_if_t<std::is_integral_v<T>>* = nullptr)
{
    return lhs % rhs;
}
template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
inline constexpr bool NotRotated(const T& theta)
{
    return AlmostEqual(Mod(theta, twoPi<T>), T(0));
}
template <typename T>
inline constexpr T Fract(const T& lhs)
{
    return lhs - std::floor(lhs);
}
template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
inline constexpr T Invert(const T& lhs)
{
    return T(1) / lhs;
}

}; /*namespace linalg*/

#endif /*LINALG_UTILS_HPP_*/