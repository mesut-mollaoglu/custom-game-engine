#include "swizzle.hpp"
#include "vector.hpp"
#include "utils.hpp"
#include <iostream>

template <typename T, len_t... Args>
template <typename F>
inline constexpr linalg::Swizzle<T, Args...>::operator linalg::Vector<F, S>() const
{
    Vector<F, S> res;
    for(len_t i = 0; i < S; i++)
        res[i] = static_cast<F>((*this)[i]);
    return res;
}

template <typename T, len_t... Args>
template <typename F, len_t... Fs, typename>
inline constexpr linalg::Swizzle<T, Args...>::operator linalg::Swizzle<F, Fs...>() const
{
    Swizzle<F, Fs...> res;
    for(len_t i = 0; i < S; i++)
        res[i] = static_cast<F>((*this)[i]);
    return res;
}

template <typename T, len_t... Args>
template <typename F, len_t... Fs, typename>
inline constexpr linalg::Swizzle<T, Args...>& linalg::Swizzle<T, Args...>::operator=(const Swizzle<F, Fs...>& lhs)
{
    for(len_t i = 0; i < S; i++)
        (*this)[i] = static_cast<T>(lhs[i]);
    return *this;
}

template <typename T, len_t... Args>
template <typename F>
inline constexpr linalg::Swizzle<T, Args...>& linalg::Swizzle<T, Args...>::operator=(const Vector<F, S>& lhs)
{
    for(len_t i = 0; i < S; i++)
        (*this)[i] = static_cast<T>(lhs[i]);
    return *this;
}

template <typename T, len_t... Args>
inline constexpr len_t linalg::Swizzle<T, Args...>::Size() const
{
    return S;
}

template <typename T, len_t... Args>
inline constexpr linalg::Swizzle<T, Args...>& linalg::Swizzle<T, Args...>::operator++()
{
    for(len_t i = 0; i < S; i++)
        ++(*this)[i];
    return *this; 
}

template <typename T, len_t... Args>
inline constexpr linalg::Swizzle<T, Args...>& linalg::Swizzle<T, Args...>::operator--()
{
    for(len_t i = 0; i < S; i++)
        --(*this)[i];
    return *this;
}

template <typename T, len_t... Args>
inline constexpr linalg::Swizzle<T, Args...> linalg::Swizzle<T, Args...>::operator++(int)
{
    const Swizzle<T, Args...> res = *this;
    ++(*this);
    return res;
}

template <typename T, len_t... Args>
inline constexpr linalg::Swizzle<T, Args...> linalg::Swizzle<T, Args...>::operator--(int)
{
    const Swizzle<T, Args...> res = *this;
    --(*this);
    return res;
}

template <typename U, len_t... Us>
inline constexpr linalg::Swizzle<U, Us...>& operator+(const linalg::Swizzle<U, Us...>& lhs)
{
    return lhs;
}

template <typename U, len_t... Us>
inline std::ostream& operator<<(std::ostream& os, const linalg::Swizzle<U, Us...>& rhs)
{
    return os << static_cast<linalg::Vector<U, sizeof...(Us)>>(rhs);
}

template <typename U, len_t... Us>
inline std::istream& operator>>(std::istream& is, linalg::Swizzle<U, Us...>& rhs)
{
    len_t count = 0;
    char c;
    U value = U(0);
    while(count <= rhs.Size())
    {
        is >> c;
        if(c == '{' || c == ',')
        {
            is >> value;
            rhs[count] = value;
            ++count;
        }
        else if(c == '}')
            break;
    }
    if(count != rhs.Size())
        throw std::runtime_error("Swizzle size is wrong!");
    return is;
}

template <typename T, len_t... Args>
inline constexpr const T& linalg::Swizzle<T, Args...>::operator[](const len_t& index) const
{
    if(CheckIndex(index, S))
        return m_data[s_kIndices[index]];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t... Args>
inline constexpr T& linalg::Swizzle<T, Args...>::operator[](const len_t& index)
{
    if(CheckIndex(index, S))
        return m_data[s_kIndices[index]];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t... Args>
inline constexpr T* linalg::Swizzle<T, Args...>::GetAddressOf()
{
    return &(*this)[0];
}

template <typename T, len_t... Args>
inline constexpr const T* linalg::Swizzle<T, Args...>::GetAddressOf() const
{
    return &(*this)[0];
}

template <typename Q, len_t... Qs, typename U, len_t... Us, typename>
inline constexpr bool operator==(
    const linalg::Swizzle<Q, Qs...>& lhs,
    const linalg::Swizzle<U, Us...>& rhs)
{
    if(lhs.Size() != rhs.Size())
        return false;
    for(len_t i = 0; i < lhs.Size(); i++)
        if(!linalg::AlmostEqual(lhs[i], rhs[i]))
            return false;
    return true;
}

template <typename Q, len_t... Qs, typename U, len_t M, typename>
inline constexpr bool operator==(
    const linalg::Swizzle<Q, Qs...>& lhs,
    const linalg::Vector<U, M>& rhs)
{
    if(lhs.Size() != rhs.Size())
        return false;
    for(len_t i = 0; i < lhs.Size(); i++)
        if(!linalg::AlmostEqual(lhs[i], rhs[i]))
            return false;
    return true;
}

template <typename Q, len_t... Qs, typename U, typename>
inline constexpr bool operator==(
    const linalg::Swizzle<Q, Qs...>& lhs,
    const U& rhs)
{
    for(len_t i = 0; i < lhs.Size(); i++)
        if(lhs[i] != rhs)
            return false;
    return true;    
}

template <typename Q, typename U, len_t... Us, typename>
inline constexpr bool operator==(
    const Q& lhs,
    const linalg::Swizzle<U, Us...>& rhs)
{
    for(len_t i = 0; i < rhs.Size(); i++)
        if(lhs != rhs[i])
            return false;
    return false;
}