#include "vector.hpp"
#include "swizzle.hpp"
#include "utils.hpp"
#include "random.hpp"
#include <iostream>

/*frequently instantiated templates*/
extern template class linalg::Vector<int32_t, 2>;
extern template class linalg::Vector<float, 2>;
extern template class linalg::Vector<float, 3>;
extern template class linalg::Vector<float, 4>;

template <typename T, len_t N, typename Dummy>
template <typename... Args, typename>
inline constexpr linalg::Vector<T, N, Dummy>::Vector(const T& x, const Args&... args)
: m_data{x, static_cast<T>(args)...} {}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N, Dummy>& linalg::Vector<T, N, Dummy>::operator=(const T& scalar)
{
    for(len_t i = 0; i < N; i++)
        m_data[i] = scalar;
    return *this;
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N, Dummy>::Vector(const T& scalar)
{
    for(len_t i = 0; i < N; i++) 
        m_data[i] = scalar;
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N, Dummy>::Vector(const T(&d)[N])
{
    for(len_t i = 0; i < N; i++) 
        m_data[i] = d[i];
}

template <typename T, len_t N, typename Dummy>
template <len_t M, typename... Args, typename>
inline constexpr linalg::Vector<T, N, Dummy>::Vector(const Vector<T, M>& lhs, const Args&... args)
{
    const T arr[] = {static_cast<T>(args)...};
    for(len_t i = 0; i < N; i++)
        m_data[i] = i < M ? lhs[i] : arr[i - M];
}

template <typename T, len_t N, typename Dummy>
template <len_t... Args>
inline constexpr linalg::Vector<T, N, Dummy>::Vector(const Vector<T, Args>&... vec)
{
    len_t i = 0, j = 0;
    ([&]
    {
        for(; j < Args; j++, i++)
            this->m_data[i] = vec[j];
        j = 0;
    }(), ...);
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N> linalg::Vector<T, N, Dummy>::Random(const T& lo, const T& hi)
{
    Vector<T, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = Random::Next(lo, hi);
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N> linalg::Vector<T, N, Dummy>::Random(const Vector<T, N>& lo, const Vector<T, N>& hi)
{
    Vector<T, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = Random::Next(lo[i], hi[i]);
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N> linalg::Vector<T, N, Dummy>::One()
{
    return Vector<T, N>{T(1)};
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N> linalg::Vector<T, N, Dummy>::Zero()
{
    return Vector<T, N>{T(0)};
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Matrix<T, N+1, N+1> linalg::Vector<T, N, Dummy>::ToScaleMatrix() const
{
    Matrix<T, N+1, N+1> res;
    for(len_t i = 0; i < N; i++)
        res[i][i] = (*this)[i];
    res[N][N] = T(1);
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Matrix<T, N+1, N+1> linalg::Vector<T, N, Dummy>::ToTranslationMatrix() const
{
    Matrix<T, N+1, N+1> res;
    for(len_t i = 0; i < N; i++)
        res[N][i] = (*this)[i];
    res[N][N] = T(1);
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N> linalg::Vector<T, N, Dummy>::FromScaleMatrix(const Matrix<T, N+1, N+1>& mat)
{
    Vector<T, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = mat[i].Mag();
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N> linalg::Vector<T, N, Dummy>::FromTranslationMatrix(const Matrix<T, N+1, N+1>& mat)
{
    Vector<T, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = mat[N][i];
    return res;
}

template <typename T, len_t N>
inline constexpr linalg::Matrix<T, N+1, N+1> ToTranslationMatrix(const linalg::Vector<T, N>& vec)
{
    return vec.ToTranslationMatrix();
}

template <typename T, len_t N>
inline constexpr linalg::Matrix<T, N+1, N+1> ToScaleMatrix(const linalg::Vector<T, N>& vec)
{
    return vec.ToScaleMatrix();
}

template <typename T, len_t N, typename Dummy>
template <len_t... Args>
inline constexpr linalg::Vector<T, sizeof...(Args)> linalg::Vector<T, N, Dummy>::Swizzle() const
{
    const len_t size = sizeof...(Args);
    const len_t sw[] = {Args...};
    Vector<T, size> res;
    for(len_t i = 0; i < size; i++)
        res[i] = (*this)[sw[i]];
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr len_t linalg::Vector<T, N, Dummy>::Size() const
{
    return N;
}

template <typename T, len_t N, typename Dummy>
inline constexpr T linalg::Vector<T, N, Dummy>::Mag2() const
{
    T res = T(0);
    for(len_t i = 0; i < N; i++)
        res += m_data[i] * m_data[i];
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr T linalg::Vector<T, N, Dummy>::Mag() const
{
    return std::sqrt(Mag2());
}

template <typename T, len_t N, typename Dummy>
inline constexpr linalg::Vector<T, N> linalg::Vector<T, N, Dummy>::Norm() const
{
    const T mag = this->Mag();
    return ((mag == T(0) || mag == T(1)) ? *this : *this / mag);
}

template <typename T, len_t N, typename Dummy>
template <typename F>
inline constexpr linalg::Vector<T, N, Dummy>::operator Vector<F, N>() const
{
    Vector<F, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = static_cast<F>(m_data[i]);
    return res;
}

template <typename T, len_t N, typename Dummy>
inline constexpr T& linalg::Vector<T, N, Dummy>::operator[](const len_t& index)
{
    if(CheckIndex(index, N))
        return m_data[index];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t N, typename Dummy>
inline constexpr const T& linalg::Vector<T, N, Dummy>::operator[](const len_t& index) const
{
    if(CheckIndex(index, N))
        return m_data[index];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t N, typename Dummy>
inline constexpr T* linalg::Vector<T, N, Dummy>::GetAddressOf()
{
    return &(*this)[0];
}

template <typename T, len_t N, typename Dummy>
inline constexpr const T* linalg::Vector<T, N, Dummy>::GetAddressOf() const
{
    return &(*this)[0];
}

template <typename T>
inline constexpr linalg::Vector<T, 1>& linalg::Vector<T, 1>::operator=(const T& scalar)
{
    x = scalar;
    return *this;
}

template <typename T>
inline constexpr linalg::Vector<T, 1>::Vector(const T& scalar) : x(scalar) {}

template <typename T>
inline constexpr linalg::Vector<T, 1>::Vector(const Vector<T, 2>& v) : x(v.x) {}

template <typename T>
inline constexpr linalg::Vector<T, 1>::Vector(const Vector<T, 3>& v) : x(v.x) {}

template <typename T>
inline constexpr linalg::Vector<T, 1>::Vector(const Vector<T, 4>& v) : x(v.x) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 1>::Vector(const Vector<A, 1>& v) : x(static_cast<T>(v.x)) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 1>::Vector(const Vector<A, 2>& v) : x(static_cast<T>(v.x)) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 1>::Vector(const Vector<A, 3>& v) : x(static_cast<T>(v.x)) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 1>::Vector(const Vector<A, 4>& v) : x(static_cast<T>(v.x)) {}

template <typename T>
inline constexpr linalg::Vector<T, 1> linalg::Vector<T, 1>::Random(const T& lo, const T& hi)
{
    return Vector<T, 1>{Random::Next(lo, hi)};
}

template <typename T>
inline constexpr linalg::Vector<T, 1> linalg::Vector<T, 1>::Random(const Vector<T, 1>& lo, const Vector<T, 1>& hi)
{
    return Vector<T, 1>{Random::Next(lo.x, hi.x)};
}

template <typename T>
inline constexpr len_t linalg::Vector<T, 1>::Size() const
{
    return 1;
}

template <typename T>
inline constexpr linalg::Vector<T, 1> linalg::Vector<T, 1>::Norm() const
{
    return Vector<T, 1>{T(1)};
}

template <typename T>
inline constexpr T linalg::Vector<T, 1>::Mag2() const 
{
    return x * x;
}

template <typename T>
inline constexpr T linalg::Vector<T, 1>::Mag() const 
{
    return x;
}

template <typename T>
template <typename F>
inline constexpr linalg::Vector<T, 1>::operator Vector<F, 1>() const
{
    return Vector<F, 1>{static_cast<F>(x)};
}

template <typename T>
inline constexpr T& linalg::Vector<T, 1>::operator[](const len_t& index)
{
    if(index == 0)
        return x;
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T>
inline constexpr const T& linalg::Vector<T, 1>::operator[](const len_t& index) const
{
    if(index == 0)
        return x;
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T>
inline constexpr T* linalg::Vector<T, 1>::GetAddressOf()
{
    return &(*this)[0];
}

template <typename T>
inline constexpr const T* linalg::Vector<T, 1>::GetAddressOf() const
{
    return &(*this)[0];
}

template <typename T>
inline constexpr linalg::Vector<T, 2>& linalg::Vector<T, 2>::operator=(const T& scalar)
{
    x = scalar;
    y = scalar;
    return *this;
}

template <typename T>
inline constexpr linalg::Vector<T, 2>::Vector(const T& scalar) : x(scalar), y(scalar) {}

template <typename T>
inline constexpr linalg::Vector<T, 2>::Vector(const T& x, const T& y) : x(x), y(y) {}

template <typename T>
inline constexpr linalg::Vector<T, 2>::Vector(const Vector<T, 3>& v) : x(v.x), y(v.y) {}

template <typename T>
inline constexpr linalg::Vector<T, 2>::Vector(const Vector<T, 4>& v) : x(v.x), y(v.y) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 2>::Vector(const Vector<A, 1>& v) 
: x(static_cast<T>(v.x)), y(static_cast<T>(v.x)) {}

template <typename T>
template <typename A> 
inline constexpr linalg::Vector<T, 2>::Vector(const Vector<A, 3>& v) 
: x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}

template <typename T>
template <typename A> 
inline constexpr linalg::Vector<T, 2>::Vector(const Vector<A, 4>& v) 
: x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Vector<T, 2>::Vector(const Vector<A, 1>& x, const Vector<B, 1>& y)
: x(static_cast<T>(x.x)), y(static_cast<T>(y.x)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Vector<T, 2>::Vector(const A& x, const B& y) 
: x(static_cast<T>(x)), y(static_cast<T>(y)) {}

template <typename T>
template <typename A, typename B, typename>
inline constexpr linalg::Vector<T, 2>::Vector(const A& x, const Vector<B, 1>& y)
: x(static_cast<T>(x)), y(static_cast<T>(y.x)) {}

template <typename T>
template <typename A, typename B, typename>
inline constexpr linalg::Vector<T, 2>::Vector(const Vector<A, 1>& x, const B& y)
: x(static_cast<T>(x.x)), y(static_cast<T>(y)) {}

template <typename T>
template <typename F, len_t S0, len_t S1>
inline constexpr linalg::Vector<T, 2>::operator linalg::Swizzle<F, S0, S1>() const
{
    linalg::Swizzle<F, S0, S1> res;
    res[0] = static_cast<F>(x);
    res[1] = static_cast<F>(y);
    return res;
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Random(const T& lo, const T& hi)
{
    return 
    {
        Random::Next(lo, hi),
        Random::Next(lo, hi)
    };
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Random(const Vector<T, 2>& lo, const Vector<T, 2>& hi)
{
    return 
    {
        Random::Next(lo.x, hi.x),
        Random::Next(lo.y, hi.y)
    };
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::FromAngle(const T& theta)
{
    return Vector<T, 2>{std::cos(theta), std::sin(theta)};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::FromTranslationMatrix(const Matrix<T, 3, 3>& mat)
{
    return {mat[2][0], mat[2][1]};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::FromScaleMatrix(const Matrix<T, 3, 3>& mat)
{
    return 
    {
        Vector<T, 2>{mat[0].xy}.Mag(),
        Vector<T, 2>{mat[1].xy}.Mag()
    };
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::FromShearMatrix(const Matrix<T, 3, 3>& mat)
{
    //TODO
    return linalg::Vector<T, 2>::Zero();
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Zero()
{
    return Vector<T, 2>{T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::One()
{
    return Vector<T, 2>{T(1)};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Right()
{
    return {T(1), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Up()
{
    return {T(0), T(1)};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::UnitX()
{
    return {T(1), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::UnitY()
{
    return {T(0), T(1)};
}

template <typename T>
template <len_t... Args>
inline constexpr linalg::Vector<T, sizeof...(Args)> linalg::Vector<T, 2>::Swizzle() const
{
    const len_t size = sizeof...(Args);
    const len_t sw[] = {Args...};
    Vector<T, size> res;
    for(len_t i = 0; i < size; i++)
        res[i] = (*this)[sw[i]];
    return res;
}

template <typename T>
inline constexpr len_t linalg::Vector<T, 2>::Size() const 
{
    return 2;
}

template <typename T>
inline constexpr T linalg::Vector<T, 2>::Mag2() const
{
    return x * x + y * y;
}

template <typename T>
inline constexpr T linalg::Vector<T, 2>::Mag() const
{
    return std::sqrt(Mag2());
}

template <typename T>
inline constexpr T linalg::Vector<T, 2>::Area() const
{
    return w * h;
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Perp() const
{
    return {-y, x};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Norm() const
{
    const T mag = this->Mag();
    return ((mag == T(0) || mag == T(1)) ? *this : *this / mag);
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Rotate(const T& theta, const T& ox, const T& oy) const
{
    if(NotRotated(theta))
        return *this;
    else
        return
        {
            ox + (std::cos(theta) * (this->x - ox) - std::sin(theta) * (this->y - oy)),
            oy + (std::sin(theta) * (this->x - ox) + std::cos(theta) * (this->y - oy))
        };
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Vector<T, 2>::Rotate(const T& theta, const Vector<T, 2>& origin) const
{
    return Rotate(theta, origin.x, origin.y);
}

template <typename T>
inline constexpr linalg::Vector<T, 2> Rotate(
    const T& theta,
    const linalg::Vector<T, 2>& pos,
    const linalg::Vector<T, 2>& origin)
{
    return pos.Rotate(theta, origin);
}

template <typename T>
template <typename F> 
inline constexpr linalg::Vector<T, 2>::operator linalg::Vector<F, 2>() const
{
    return 
    {
        static_cast<F>(x), 
        static_cast<F>(y)
    };
}

template <typename T>
inline constexpr T& linalg::Vector<T, 2>::operator[](const len_t& index)
{
    switch(index)
    {
        case 0: return x;
        case 1: return y;
        default: throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline constexpr const T& linalg::Vector<T, 2>::operator[](const len_t& index) const
{
    switch(index)
    {
        case 0: return x;
        case 1: return y;
        default: throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline constexpr T* linalg::Vector<T, 2>::GetAddressOf()
{
    return &(*this)[0];
}

template <typename T>
inline constexpr const T* linalg::Vector<T, 2>::GetAddressOf() const
{
    return &(*this)[0];
}

template <typename T>
inline constexpr linalg::Vector<T, 3>& linalg::Vector<T, 3>::operator=(const T& scalar)
{
    x = scalar;
    y = scalar;
    z = scalar;
    return *this;
}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const T& scalar) : x(scalar), y(scalar), z(scalar) {}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<T, 2>& xy, const T& z) : x(xy.x), y(xy.y), z(z) {}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const T& x, const Vector<T, 2>& yz) : x(x), y(yz.x), z(yz.y) {}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<T, 4>& v) : x(v.x), y(v.y), z((v.z)) {}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const T& x, const T& y, const T& z) : x(x), y(y), z(z) {}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<T, 1>& x, const Vector<T, 1>& y, const Vector<T, 1>& z) : x(x.x), y(y.x), z(z.x) {}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<T, 1>& x, const Vector<T, 2>& yz) : x(x.x), y(yz.x), z(yz.y) {}

template <typename T>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<T, 2>& xy, const Vector<T, 1>& z) : x(xy.x), y(xy.y), z(z.x) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<A, 1>& v)
: x(static_cast<T>(v.x)), y(static_cast<T>(v.x)), z(static_cast<T>(v.x)) {}

template <typename T>
template <typename A, typename B, typename>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<A, 2>& xy, const B& z) 
: x(static_cast<T>(xy.x)), y(static_cast<T>(xy.y)), z(static_cast<T>(z)) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<A, 4>& v)
: x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(v.z)) {}

template <typename T>
template <typename A, typename B, typename>
inline constexpr linalg::Vector<T, 3>::Vector(const A& x, const Vector<B, 2>& yz)
: x(static_cast<T>(x)), y(static_cast<T>(yz.x)), z(static_cast<T>(yz.y)) {}

template <typename T>
template <typename A, typename B, typename C>
inline constexpr linalg::Vector<T, 3>::Vector(const A& x, const B& y, const C& z)
: x(static_cast<T>(x)), y(static_cast<T>(y)), z(static_cast<T>(z)) {}

template <typename T>
template <typename A, typename B, typename C>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<A, 1>& x, const Vector<B, 1>& y, const Vector<C, 1>& z) 
: x(static_cast<T>(x.x)), y(static_cast<T>(y.x)), z(static_cast<T>(z.x)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<A, 1>& x, const Vector<B, 2>& yz) 
: x(static_cast<T>(x.x)), y(static_cast<T>(yz.x)), z(static_cast<T>(yz.y)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Vector<T, 3>::Vector(const Vector<A, 2>& xy, const Vector<B, 1>& z) 
: x(static_cast<T>(xy.x)), y(static_cast<T>(xy.y)), z(static_cast<T>(z.x)) {}

template <typename T>
template <typename F, len_t S0, len_t S1, len_t S2>
inline constexpr linalg::Vector<T, 3>::operator linalg::Swizzle<F, S0, S1, S2>() const
{
    linalg::Swizzle<F, S0, S1, S2> res;
    for(len_t i = 0; i < 3; i++)
        res[i] = static_cast<F>((*this)[i]);
    return res;
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::Random(const T& lo, const T& hi)
{
    return 
    {
        Random::Next(lo, hi),
        Random::Next(lo, hi),
        Random::Next(lo, hi)
    };
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::Random(const Vector<T, 3>& lo, const Vector<T, 3>& hi)
{
    return
    {
        Random::Next(lo.x, hi.x),
        Random::Next(lo.y, hi.y),
        Random::Next(lo.z, hi.z)
    };
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::Zero()
{
    return Vector<T, 3>{T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::One()
{
    return Vector<T, 3>{T(1)};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::Right()
{
    return {T(1), T(0), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::Up()
{
    return {T(0), T(1), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::Forward()
{
    return {T(0), T(0), T(1)};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::UnitX()
{
    return {T(1), T(0), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::UnitY()
{
    return {T(0), T(1), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::UnitZ()
{
    return {T(0), T(0), T(1)};
}

template <typename T>
template <len_t... Args>
inline constexpr linalg::Vector<T, sizeof...(Args)> linalg::Vector<T, 3>::Swizzle() const
{
    const len_t size = sizeof...(Args);
    const len_t sw[] = {Args...};
    Vector<T, size> res;
    for(len_t i = 0; i < size; i++)
        res[i] = (*this)[sw[i]];
    return res;
}

template <typename T>
inline constexpr len_t linalg::Vector<T, 3>::Size() const 
{
    return 3;
}

template <typename T>
inline constexpr T linalg::Vector<T, 3>::Volume() const
{
    return x * y * z;
}

template <typename T>
inline constexpr T linalg::Vector<T, 3>::Mag2() const
{
    return x * x + y * y + z * z;
}

template <typename T>
inline constexpr T linalg::Vector<T, 3>::Mag() const
{
    return std::sqrt(Mag2());
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Vector<T, 3>::Norm() const
{
    const T mag = this->Mag();
    return ((mag == T(0) || mag == T(1)) ? *this : *this / mag);
}

template <typename T>
template <typename F> 
inline constexpr linalg::Vector<T, 3>::operator Vector<F, 3>() const
{
    return 
    {
        static_cast<F>(x), 
        static_cast<F>(y),
        static_cast<F>(z)
    };
}

template <typename T>
inline constexpr T& linalg::Vector<T, 3>::operator[](const len_t& index)
{
    switch(index)
    {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        default: throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline constexpr const T& linalg::Vector<T, 3>::operator[](const len_t& index) const
{
    switch(index)
    {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        default: throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline constexpr T* linalg::Vector<T, 3>::GetAddressOf()
{
    return &(*this)[0];
}

template <typename T>
inline constexpr const T* linalg::Vector<T, 3>::GetAddressOf() const
{
    return &(*this)[0];
}

template <typename T>
inline constexpr linalg::Vector<T, 4>& linalg::Vector<T, 4>::operator=(const T& scalar)
{
    x = scalar;
    y = scalar;
    z = scalar;
    w = scalar;
    return *this;
}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const T& scalar) : x(scalar), y(scalar), z(scalar), w(scalar) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const T& x, const Vector<T, 3>& yzw) : x(x), y(yzw.x), z(yzw.y), w(yzw.z) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 2>& xy, const Vector<T, 2>& zw) : x(xy.x), y(xy.y), z(zw.x), w(zw.y) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const T& x, const Vector<T, 2>& yz, const T& w) : x(x), y(yz.x), z(yz.y), w(w) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 2>& xy, const T& z, const T& w) : x(xy.x), y(xy.y), z(z), w(w) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 3>& xyz, const T& w) : x(xyz.x), y(xyz.y), z(xyz.z), w(w) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const T& x, const T& y, const T& z, const T& w) : x(x), y(y), z(z), w(w) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 1>& x, const Vector<T, 3>& yzw) : x(x.x), y(yzw.x), z(yzw.y), w(yzw.z) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 1>& x, const Vector<T, 2>& yz, const Vector<T, 1>& w) : x(x.x), y(yz.x), z(yz.y), w(w.x) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 2>& xy, const Vector<T, 1>& z, const Vector<T, 1>& w) : x(xy.x), y(xy.y), z(z.x), w(w.x) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 3>& xyz, const Vector<T, 1>& w) : x(xyz.x), y(xyz.y), z(xyz.z), w(w.x) {}

template <typename T>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<T, 1>& x, const Vector<T, 1>& y, const Vector<T, 1>& z, const Vector<T, 1>& w)
: x(x.x), y(y.x), z(z.x), w(w.x) {}

template <typename T>
template <typename A>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 1>& v)
: x(static_cast<T>(v.x)), y(static_cast<T>(v.x)), z(static_cast<T>(v.x)), w(static_cast<T>(v.x)) {}

template <typename T>
template <typename A, typename B, typename>
inline constexpr linalg::Vector<T, 4>::Vector(const A& x, const Vector<B, 3>& yzw) 
: x(static_cast<T>(x)), y(static_cast<T>(yzw.x)), z(static_cast<T>(yzw.y)), w(static_cast<T>(yzw.z)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 2>& xy, const Vector<B, 2>& zw) 
: x(static_cast<T>(xy.x)), y(static_cast<T>(xy.y)), z(static_cast<T>(zw.x)), w(static_cast<T>(zw.y)) {}

template <typename T>
template <typename A, typename B, typename C>
inline constexpr linalg::Vector<T, 4>::Vector(const A& x, const Vector<B, 2>& yz, const C& w) 
: x(static_cast<T>(x)), y(static_cast<T>(yz.x)), z(static_cast<T>(yz.y)), w(static_cast<T>(w)) {}

template <typename T>
template <typename A, typename B, typename C>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 2>& xy, const B& z, const C& w) 
: x(static_cast<T>(xy.x)), y(static_cast<T>(xy.y)), z(static_cast<T>(z)), w(static_cast<T>(w)) {}

template <typename T>
template <typename A, typename B, typename>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 3>& xyz, const B& w)
: x(static_cast<T>(xyz.x)), y(static_cast<T>(xyz.y)), z(static_cast<T>(xyz.z)), w(static_cast<T>(w)) {}

template <typename T>
template <typename A, typename B, typename C, typename D>
inline constexpr linalg::Vector<T, 4>::Vector(const A& x, const B& y, const C& z, const D& w)
: x(static_cast<T>(x)), y(static_cast<T>(y)), z(static_cast<T>(z)), w(static_cast<T>(w)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 1>& x, const Vector<B, 3>& yzw) 
: x(static_cast<T>(x.x)), y(static_cast<T>(yzw.x)), z(static_cast<T>(yzw.y)), w(static_cast<T>(yzw.z)) {}

template <typename T>
template <typename A, typename B, typename C>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 1>& x, const Vector<B, 2>& yz, const Vector<C, 1>& w) 
: x(static_cast<T>(x.x)), y(static_cast<T>(yz.x)), z(static_cast<T>(yz.y)), w(static_cast<T>(w.x)) {}

template <typename T>
template <typename A, typename B, typename C>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 2>& xy, const Vector<B, 1>& z, const Vector<C, 1>& w) 
: x(static_cast<T>(xy.x)), y(static_cast<T>(xy.y)), z(static_cast<T>(z.x)), w(static_cast<T>(w.x)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 3>& xyz, const Vector<B, 1>& w) 
: x(static_cast<T>(xyz.x)), y(static_cast<T>(xyz.y)), z(static_cast<T>(xyz.z)), w(static_cast<T>(w.x)) {}

template <typename T>
template <typename A, typename B, typename C, typename D>
inline constexpr linalg::Vector<T, 4>::Vector(const Vector<A, 1>& x, const Vector<B, 1>& y, const Vector<C, 1>& z, const Vector<D, 1>& w)
: x(static_cast<T>(x.x)), y(static_cast<T>(y.x)), z(static_cast<T>(z.x)), w(static_cast<T>(w.x)) {}

template <typename T>
template <typename F, len_t S0, len_t S1, len_t S2, len_t S3>
inline constexpr linalg::Vector<T, 4>::operator linalg::Swizzle<F, S0, S1, S2, S3>() const
{
    linalg::Swizzle<F, S0, S1, S2, S3> res;
    for(len_t i = 0; i < 4; i++)
        res[i] = static_cast<F>((*this)[i]);
    return res;
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::Random(const Vector<T, 4>& lo, const Vector<T, 4>& hi)
{
    return
    {
        Random::Next(lo.x, hi.x),
        Random::Next(lo.y, hi.y),
        Random::Next(lo.z, hi.z),
        Random::Next(lo.w, hi.w)
    };
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::Random(const T& lo, const T& hi)
{
    return 
    {
        Random::Next(lo, hi),
        Random::Next(lo, hi),
        Random::Next(lo, hi),
        Random::Next(lo, hi)
    };
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::One()
{
    return Vector<T, 4>{T(1)};
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::Zero()
{
    return Vector<T, 4>{T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::UnitX()
{
    return {T(1), T(0), T(0), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::UnitY()
{
    return {T(0), T(1), T(0), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::UnitZ()
{
    return {T(0), T(0), T(1), T(0)};
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::UnitW()
{
    return {T(0), T(0), T(0), T(1)};
}

template <typename T>
template <len_t... Args>
inline constexpr linalg::Vector<T, sizeof...(Args)> linalg::Vector<T, 4>::Swizzle() const
{
    const len_t size = sizeof...(Args);
    const len_t sw[] = {Args...};
    Vector<T, size> res;
    for(len_t i = 0; i < size; i++)
        res[i] = (*this)[sw[i]];
    return res;
}

template <typename T>
inline constexpr len_t linalg::Vector<T, 4>::Size() const 
{
    return 4;
}

template <typename T>
inline constexpr T linalg::Vector<T, 4>::Mag2() const
{
    return x * x + y * y + z * z + w * w;
}

template <typename T>
inline constexpr T linalg::Vector<T, 4>::Mag() const
{
    return std::sqrt(Mag2());
}

template <typename T>
inline constexpr linalg::Vector<T, 4> linalg::Vector<T, 4>::Norm() const
{
    const T mag = this->Mag();
    return ((mag == T(0) || mag == T(1)) ? *this : *this / mag);
}

template <typename T>
template <typename F> 
inline constexpr linalg::Vector<T, 4>::operator Vector<F, 4>() const
{
    return 
    {
        static_cast<F>(x), 
        static_cast<F>(y), 
        static_cast<F>(z), 
        static_cast<F>(w)
    };
}

template <typename T>
inline constexpr T& linalg::Vector<T, 4>::operator[](const len_t& index)
{
    switch(index)
    {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        case 3: return w;
        default: throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline constexpr const T& linalg::Vector<T, 4>::operator[](const len_t& index) const
{
    switch(index)
    {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        case 3: return w;
        default: throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline constexpr T* linalg::Vector<T, 4>::GetAddressOf()
{
    return &(*this)[0];
}

template <typename T>
inline constexpr const T* linalg::Vector<T, 4>::GetAddressOf() const
{
    return &(*this)[0];
}

template <typename T, len_t N>
inline size_t std::hash<linalg::Vector<T, N>>::operator()(const linalg::Vector<T, N>& vec) const
{
    return std::hash<const char*>()(reinterpret_cast<const char*>(vec.GetAddressOf()));
}