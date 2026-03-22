#ifndef LINALG_RANDOM_HPP_
#define LINALG_RANDOM_HPP_

#include <cstdint>
#include <type_traits>

namespace Random
{
    class Seed
    {
        friend class Impl;
    private:
        static uint32_t s_state;
        inline static constexpr uint32_t M = 2147483647u;
        inline static constexpr float F = 4294967295.0f;
    public:
        static void Set(uint32_t s);
    };
    class Impl
    {
        friend class Seed;
    private:
        static uint32_t GenerateRandomNumber();
    public:
        template <typename T>
        static T Next(const T& lo, const T& hi);
    };
    template <typename T>
    T Next(const T& lo, const T& hi);
    template <typename T>
    decltype(auto) FromContainer(T& x); /*TODO: use SFINAE*/
    template <typename T>
    auto FromContainer(T&& x);
}; /*namespace Random*/

#include "random.inl"

#endif /*LINALG_RANDOM_HPP_*/