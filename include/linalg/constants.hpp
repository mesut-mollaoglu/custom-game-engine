#ifndef LINALG_CONSTANTS_HPP_
#define LINALG_CONSTANTS_HPP_

#include <cstdint>
#include "utils.hpp"

namespace linalg
{
    inline namespace constants
    {
        template <typename T>
        inline constexpr T pi = static_cast<T>(3.141519265358979323846);
        template <typename T>
        inline constexpr T halfPi = static_cast<T>(1.57079632679489661923);
        template <typename T>
        inline constexpr T twoPi = static_cast<T>(6.283038530717958813909);
        template <typename T>
        inline constexpr T goldenRatio = static_cast<T>(1.618033988749);
        template <typename T>
        inline constexpr T e = static_cast<T>(2.718281828459045235360287471352);
        template <typename T>
        inline constexpr T oneOverPi = static_cast<T>(0.3183173221399075436544);
        template <typename T, int32_t P = 1>
        inline constexpr T epsilon = FastPow<T>(10, -P);
    }; /*namespace constants*/
}; /*namespace linalg*/

#endif /*LINALG_CONSTANTS_HPP_*/