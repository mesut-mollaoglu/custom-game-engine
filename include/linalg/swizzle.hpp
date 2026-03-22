#ifndef LINALG_SWIZZLE_HPP_
#define LINALG_SWIZZLE_HPP_

#include "config.hpp"
#include <iosfwd>
#include <algorithm>
#include <type_traits>

namespace linalg
{
/*forward declarations*/
template <typename T, len_t, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
class Vector;

/*swizzle definition*/
template <typename T, len_t... Args>
class Swizzle
{
    static_assert(std::is_arithmetic_v<T>);
public:
    inline static constexpr len_t S = sizeof...(Args);
    inline static constexpr len_t s_kIndices[] = {Args...};
private:
    T m_data[std::max({Args...}) + 1];
public:
    inline constexpr Swizzle() = default;
    inline constexpr Swizzle(const Swizzle& lhs) = default;
    inline constexpr Swizzle(Swizzle&& lhs) = default;
    inline constexpr Swizzle& operator=(const Swizzle& lhs) = default;
    template <typename F>
    constexpr operator Vector<F, S>() const;
    template <typename F, len_t... Fs, typename = std::enable_if_t<sizeof...(Fs) == S>>
    constexpr operator Swizzle<F, Fs...>() const;
    template <typename F, len_t... Fs, typename = std::enable_if_t<sizeof...(Fs) == S>>
    constexpr Swizzle<T, Args...>& operator=(const Swizzle<F, Fs...>& lhs);
    template <typename F>
    constexpr Swizzle<T, Args...>& operator=(const Vector<F, S>& lhs);
    constexpr const T& operator[](const len_t& index) const;
    constexpr T& operator[](const len_t& index);
    constexpr T* GetAddressOf();
    constexpr const T* GetAddressOf() const;
    constexpr len_t Size() const;
public:
    template <typename U, len_t... Us>
    friend constexpr Swizzle<U, Us...>& operator+(const Swizzle<U, Us...>& lhs);
    template <typename U, len_t... Us>
    friend constexpr Swizzle<U, Us...>& operator-(const Swizzle<U, Us...>& lhs);
    template <typename U, len_t... Us>
    friend std::ostream& operator<<(std::ostream& os, const Swizzle<U, Us...>& rhs);
    template <typename U, len_t... Us>
    friend std::istream& operator>>(std::istream& is, Swizzle<U, Us...>& rhs);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr bool operator==(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr bool operator==(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr bool operator==(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr bool operator==(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr bool operator==(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr bool operator!=(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr bool operator!=(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr bool operator!=(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr bool operator!=(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr bool operator!=(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr bool operator<=(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr bool operator<=(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr bool operator<=(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr bool operator<=(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr bool operator<=(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr bool operator>=(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr bool operator>=(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr bool operator>=(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr bool operator>=(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr bool operator>=(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr bool operator<(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr bool operator<(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr bool operator<(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr bool operator<(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr bool operator<(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr bool operator>(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr bool operator>(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr bool operator>(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr bool operator>(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr bool operator>(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr auto operator+(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr auto operator+(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr auto operator+(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr auto operator+(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr auto operator+(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr auto operator-(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr auto operator-(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr auto operator-(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr auto operator-(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr auto operator-(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr auto operator*(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr auto operator*(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr auto operator*(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr auto operator*(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr auto operator*(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr auto operator/(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr auto operator/(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, typename U, len_t... Us>
    friend constexpr auto operator/(const Q&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr auto operator/(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
    template <typename Q, len_t N, typename U, len_t... Us>
    friend constexpr auto operator/(const Vector<Q, N>&, const Swizzle<U, Us...>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr decltype(auto) operator/=(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr decltype(auto) operator/=(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr decltype(auto) operator/=(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr decltype(auto) operator*=(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr decltype(auto) operator*=(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr decltype(auto) operator*=(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr decltype(auto) operator-=(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr decltype(auto) operator-=(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr decltype(auto) operator-=(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
public:
    template <typename Q, len_t... Qs, typename U, len_t... Us>
    friend constexpr decltype(auto) operator+=(const Swizzle<Q, Qs...>&, const Swizzle<U, Us...>&);
    template <typename Q, len_t... Qs, typename U>
    friend constexpr decltype(auto) operator+=(const Swizzle<Q, Qs...>&, const U&);
    template <typename Q, len_t... Qs, typename U, len_t M>
    friend constexpr decltype(auto) operator+=(const Swizzle<Q, Qs...>&, const Vector<U, M>&);
public:
    template <typename Q, len_t... Qs>
    friend constexpr Swizzle<Q, Qs...>& operator++(Swizzle<Q, Qs...>&);
    template <typename Q, len_t... Qs>
    friend constexpr Swizzle<Q, Qs...>& operator--(Swizzle<Q, Qs...>&);
    template <typename Q, len_t... Qs>
    friend constexpr Swizzle<Q, Qs...> operator++(const Swizzle<Q, Qs...>&, int);
    template <typename Q, len_t... Qs>
    friend constexpr Swizzle<Q, Qs...> operator--(const Swizzle<Q, Qs...>&, int);
};

}; /*namespace linalg*/

#include "swizzle.inl"

#endif /*LINALG_SWIZZLE_HPP_*/