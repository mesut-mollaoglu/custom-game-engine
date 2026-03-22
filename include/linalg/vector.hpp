#ifndef LINALG_VECTOR_HPP_
#define LINALG_VECTOR_HPP_

#include "config.hpp"
#include "swizzle.hpp"
#include <type_traits>
#include <iosfwd>

#define SWIZZLE2(T, x, y) \
Swizzle<T, 0, 1> x##y; \
Swizzle<T, 1, 0> y##x; \
Swizzle<T, 1, 1> y##y; \
Swizzle<T, 0, 0> x##x; \
Swizzle<T, 0, 1, 0> x##y##x; \
Swizzle<T, 0, 1, 1> x##y##y; \
Swizzle<T, 0, 0, 1> x##x##y; \
Swizzle<T, 0, 0, 0> x##x##x; \
Swizzle<T, 1, 1, 0> y##y##x; \
Swizzle<T, 1, 0, 1> y##x##y; \
Swizzle<T, 1, 1, 1> y##y##y; \
Swizzle<T, 1, 0, 0> y##x##x; \
Swizzle<T, 0, 0, 0, 0> x##x##x##x; \
Swizzle<T, 0, 0, 1, 1> x##x##y##y; \
Swizzle<T, 0, 0, 1, 0> x##x##y##x; \
Swizzle<T, 0, 0, 0, 1> x##x##x##y; \
Swizzle<T, 0, 1, 1, 0> x##y##y##x; \
Swizzle<T, 0, 1, 0, 0> x##y##x##x; \
Swizzle<T, 0, 1, 0, 1> x##y##x##y; \
Swizzle<T, 0, 1, 1, 1> x##y##y##y; \
Swizzle<T, 1, 0, 0, 0> y##x##x##x; \
Swizzle<T, 1, 0, 1, 0> y##x##y##x; \
Swizzle<T, 1, 0, 1, 1> y##x##y##y; \
Swizzle<T, 1, 1, 0, 0> y##y##x##x; \
Swizzle<T, 1, 1, 0, 1> y##y##x##y; \
Swizzle<T, 1, 1, 1, 0> y##y##y##x; \
Swizzle<T, 1, 1, 1, 1> y##y##y##y; \
Swizzle<T, 1, 0, 0, 1> y##x##x##y;

#define SWIZZLE3(T, x, y, z) \
Swizzle<T, 2, 1> z##y; \
Swizzle<T, 2, 0> z##x; \
Swizzle<T, 1, 2> y##z; \
Swizzle<T, 2, 2> z##z; \
Swizzle<T, 0, 2> x##z; \
Swizzle<T, 0, 1, 2> x##y##z; \
Swizzle<T, 0, 2, 1> x##z##y; \
Swizzle<T, 0, 2, 2> x##z##z; \
Swizzle<T, 1, 0, 2> y##x##z; \
Swizzle<T, 1, 2, 0> y##z##x; \
Swizzle<T, 1, 2, 2> y##z##z; \
Swizzle<T, 2, 0, 2> z##x##z; \
Swizzle<T, 2, 2, 1> z##z##y; \
Swizzle<T, 2, 2, 0> z##z##x; \
Swizzle<T, 2, 2, 2> z##z##z; \
Swizzle<T, 2, 0, 1> z##x##y; \
Swizzle<T, 2, 1, 0> z##y##x; \
Swizzle<T, 2, 0, 0> z##x##x; \
Swizzle<T, 2, 1, 1> z##y##y; \
Swizzle<T, 2, 1, 2> z##y##z; \
Swizzle<T, 0, 0, 1, 2> x##x##y##z; \
Swizzle<T, 0, 0, 2, 1> x##x##z##y; \
Swizzle<T, 0, 0, 2, 2> x##x##z##z; \
Swizzle<T, 0, 1, 2, 2> x##y##z##z; \
Swizzle<T, 0, 1, 1, 2> x##y##y##z; \
Swizzle<T, 0, 1, 2, 1> x##y##z##y; \
Swizzle<T, 0, 1, 0, 2> x##y##x##z; \
Swizzle<T, 0, 1, 2, 0> x##y##z##x; \
Swizzle<T, 0, 0, 2, 0> x##x##z##x; \
Swizzle<T, 0, 0, 0, 2> x##x##x##z; \
Swizzle<T, 1, 0, 1, 2> y##x##y##z; \
Swizzle<T, 2, 0, 1, 2> z##x##y##z; \
Swizzle<T, 2, 0, 0, 2> z##x##x##z; \
Swizzle<T, 1, 0, 0, 2> y##x##x##z; \
Swizzle<T, 1, 2, 1, 2> y##z##y##z; \
Swizzle<T, 2, 2, 1, 2> z##z##y##z; \
Swizzle<T, 2, 1, 2, 0> z##y##z##x; \
Swizzle<T, 2, 1, 0, 2> z##y##x##z; \
Swizzle<T, 2, 1, 2, 2> z##y##z##z; \
Swizzle<T, 2, 2, 2, 2> z##z##z##z; \
Swizzle<T, 2, 0, 0, 1> z##x##x##y; \
Swizzle<T, 0, 2, 0, 1> x##z##x##y;

#define SWIZZLE4(T, x, y, z, w) \
Swizzle<T, 0, 3> x##w; \
Swizzle<T, 1, 3> y##w; \
Swizzle<T, 2, 3> z##w; \
Swizzle<T, 3, 3> w##w; \
Swizzle<T, 3, 0> w##x; \
Swizzle<T, 3, 1> w##y; \
Swizzle<T, 3, 2> w##z; \
Swizzle<T, 3, 0, 1> w##x##y; \
Swizzle<T, 3, 0, 3> w##x##w; \
Swizzle<T, 3, 1, 0> w##y##x; \
Swizzle<T, 3, 1, 1> w##y##y; \
Swizzle<T, 3, 0, 0> w##x##x; \
Swizzle<T, 3, 2, 0> w##z##x; \
Swizzle<T, 3, 0, 2> w##x##z; \
Swizzle<T, 3, 2, 2> w##z##z; \
Swizzle<T, 3, 1, 2> w##y##z; \
Swizzle<T, 3, 2, 1> w##z##y; \
Swizzle<T, 3, 3, 3> w##w##w; \
Swizzle<T, 3, 1, 3> w##y##w; \
Swizzle<T, 3, 3, 1> w##w##y; \
Swizzle<T, 3, 2, 3> w##z##w; \
Swizzle<T, 3, 3, 2> w##w##z; \
Swizzle<T, 3, 3, 0> w##w##x; \
Swizzle<T, 1, 2, 3> y##z##w; \
Swizzle<T, 3, 0, 0, 0> w##x##x##x; \
Swizzle<T, 3, 0, 0, 1> w##x##x##y; \
Swizzle<T, 3, 0, 0, 2> w##x##x##z; \
Swizzle<T, 3, 0, 0, 3> w##x##x##w; \
Swizzle<T, 3, 0, 1, 0> w##x##y##x; \
Swizzle<T, 3, 0, 2, 0> w##x##z##x; \
Swizzle<T, 3, 0, 3, 0> w##x##w##x; \
Swizzle<T, 3, 1, 0, 0> w##y##x##x; \
Swizzle<T, 3, 1, 1, 0> w##y##y##x; \
Swizzle<T, 0, 0, 0, 3> x##x##x##w; \
Swizzle<T, 0, 1, 2, 3> x##y##z##w; \
Swizzle<T, 0, 1, 0, 3> x##y##x##w; \
Swizzle<T, 0, 1, 3, 3> x##y##w##w; \
Swizzle<T, 0, 1, 1, 3> x##y##y##w; \
Swizzle<T, 0, 2, 2, 3> x##z##z##w; \
Swizzle<T, 1, 1, 1, 3> y##y##y##w; \
Swizzle<T, 2, 2, 2, 3> z##z##z##w; \
Swizzle<T, 3, 3, 3, 3> w##w##w##w; \
Swizzle<T, 0, 0, 3, 3> x##x##w##w; \
Swizzle<T, 3, 2, 0, 1> w##z##x##y; \
Swizzle<T, 3, 2, 1, 0> w##z##y##x; \
Swizzle<T, 3, 3, 1, 0> w##w##y##x; \
Swizzle<T, 3, 3, 2, 0> w##w##z##x; \
Swizzle<T, 3, 3, 3, 0> w##w##w##x; \
Swizzle<T, 3, 2, 3, 0> w##z##w##x; \
Swizzle<T, 3, 1, 2, 3> w##x##y##w; \
Swizzle<T, 3, 0, 1, 2> w##x##y##z;

namespace linalg
{
template <typename, len_t, len_t>
class Matrix;

/*Vector forward declaration in the Swizzle class already specifies the default template argument.
Doing so more than once causes an error.*/
template <typename T, len_t N, typename> 
class Vector
{
private:
    T m_data[N] = {};
public:
    inline constexpr Vector& operator=(const Vector& lhs) = default;
    inline constexpr Vector(const Vector& lhs) = default;
    inline constexpr Vector(Vector&& lhs) = default;
    template <typename... Args, typename = std::enable_if_t<(std::is_arithmetic_v<Args> && ...) && sizeof...(Args) + 1 == N>> 
    constexpr Vector(const T& x, const Args&... args);
    template <len_t... Args>
    constexpr Vector(const Vector<T, Args>&... vec);
    constexpr Vector& operator=(const T& scalar);
    constexpr explicit Vector(const T& scalar = T(0));
    constexpr Vector(const T(&d)[N]);
    template <len_t M, typename... Args, typename = std::enable_if_t<(std::is_arithmetic_v<Args> && ...) && sizeof...(Args) + M == N>>
    constexpr Vector(const Vector<T, M>& lhs, const Args&... args);
public:
    static constexpr Vector<T, N> Random(const T& lo, const T& hi);
    static constexpr Vector<T, N> Random(const Vector<T, N>& lo, const Vector<T, N>& hi);
    static constexpr Vector<T, N> FromTranslationMatrix(const Matrix<T, N+1, N+1>& mat);
    static constexpr Vector<T, N> FromScaleMatrix(const Matrix<T, N+1, N+1>& mat);
    static constexpr Vector<T, N> One();
    static constexpr Vector<T, N> Zero();
public:
    constexpr Matrix<T, N+1, N+1> ToScaleMatrix() const;
    constexpr Matrix<T, N+1, N+1> ToTranslationMatrix() const;
    template <len_t... Args>
    constexpr Vector<T, sizeof...(Args)> Swizzle() const;
    constexpr len_t Size() const;
    constexpr T Mag2() const;
    constexpr T Mag() const;
    constexpr Vector<T, N> Norm() const;
    template <typename F>
    constexpr operator Vector<F, N>() const;
    constexpr T& operator[](const len_t& index);
    constexpr const T& operator[](const len_t& index) const;
    constexpr T* GetAddressOf();
    constexpr const T* GetAddressOf() const;
public:
    template <typename U, len_t M>
    friend constexpr Matrix<U, M+1, M+1> ToScaleMatrix(const Vector<U, M>& vec);
    template <typename U, len_t M>
    friend constexpr Matrix<U, M+1, M+1> ToTranslationMatrix(const Vector<U, M>& vec);
};

template <typename T>
class Vector<T, 1>
{
public:
    union { T x; T r; T u; };
public:
    inline constexpr Vector<T, 1>& operator=(Vector<T, 1>&& v) = default;
    inline constexpr Vector<T, 1>& operator=(const Vector<T, 1>& v) = default;
    inline constexpr Vector(const Vector<T, 1>& v) = default;
    inline constexpr Vector(Vector<T, 1>&& v) = default;
    constexpr Vector<T, 1>& operator=(const T& scalar);
    constexpr explicit Vector(const T& scalar = T(0));
    constexpr Vector(const Vector<T, 2>& v);
    constexpr Vector(const Vector<T, 3>& v);
    constexpr Vector(const Vector<T, 4>& v);
    template <typename A>
    constexpr Vector(const Vector<A, 1>& v);
    template <typename A>
    constexpr Vector(const Vector<A, 2>& v);
    template <typename A>
    constexpr Vector(const Vector<A, 3>& v);
    template <typename A>
    constexpr Vector(const Vector<A, 4>& v);
public:
    static constexpr Vector<T, 1> Random(const T& lo, const T& hi);
    static constexpr Vector<T, 1> Random(const Vector<T, 1>& lo, const Vector<T, 1>& hi);
public:
    constexpr len_t Size() const;
    constexpr Vector<T, 1> Norm() const;
    constexpr T Mag2() const;
    constexpr T Mag() const;
    template <typename F>
    constexpr operator Vector<F, 1>() const;
    constexpr T& operator[](const len_t& index);
    constexpr const T& operator[](const len_t& index) const;
    constexpr T* GetAddressOf();
    constexpr const T* GetAddressOf() const;
};

template <typename T>
class Vector<T, 2>
{
public:
    union
    {
        struct { T x, y; };
        struct { T u, v; };
        struct { T s, t; };
        struct { T w, h; };
        SWIZZLE2(T, x, y)
        SWIZZLE2(T, u, v)
        SWIZZLE2(T, s, t)
    };
public:
    inline constexpr Vector<T, 2>& operator=(Vector<T, 2>&& v) = default;
    inline constexpr Vector<T, 2>& operator=(const Vector<T, 2>& v) = default;
    inline constexpr Vector(const Vector<T, 2>& v) = default;
    inline constexpr Vector(Vector<T, 2>&& v) = default;
    constexpr Vector<T, 2>& operator=(const T& scalar);
    constexpr explicit Vector(const T& scalar = T(0));
    constexpr Vector(const T& x, const T& y);
    constexpr Vector(const Vector<T, 3>& v);
    constexpr Vector(const Vector<T, 4>& v);
    template <typename A>
    constexpr Vector(const Vector<A, 1>& v);
    template <typename A>
    constexpr Vector(const Vector<A, 3>& v);
    template <typename A>
    constexpr Vector(const Vector<A, 4>& v);
    template <typename A, typename B>
    constexpr Vector(const Vector<A, 1>& x, const Vector<B, 1>& y);
    template <typename A, typename B>
    constexpr Vector(const A& x, const B& y);
    template <typename A, typename B, typename = std::enable_if_t<std::is_arithmetic_v<A>>>
    constexpr Vector(const A& x, const Vector<B, 1>& y);
    template <typename A, typename B, typename = std::enable_if_t<std::is_arithmetic_v<B>>>
    constexpr Vector(const Vector<A, 1>& x, const B& y);
    template <typename F, len_t S0, len_t S1>
    constexpr operator Swizzle<F, S0, S1>() const;
public:
    static constexpr Vector<T, 2> Random(const T& lo, const T& hi);
    static constexpr Vector<T, 2> Random(const Vector<T, 2>& lo, const Vector<T, 2>& hi);
    static constexpr Vector<T, 2> FromAngle(const T& theta);
    static constexpr Vector<T, 2> FromScaleMatrix(const Matrix<T, 3, 3>& mat);
    static constexpr Vector<T, 2> FromTranslationMatrix(const Matrix<T, 3, 3>& mat);
    static constexpr Vector<T, 2> FromShearMatrix(const Matrix<T, 3, 3>& mat);
    static constexpr Vector<T, 2> Zero();
    static constexpr Vector<T, 2> One();
    static constexpr Vector<T, 2> Right();
    static constexpr Vector<T, 2> Up();
    static constexpr Vector<T, 2> UnitX();
    static constexpr Vector<T, 2> UnitY();
public:
    template <len_t... Args>
    constexpr Vector<T, sizeof...(Args)> Swizzle() const;
    constexpr len_t Size() const;
    constexpr T Mag2() const;
    constexpr T Mag() const;
    constexpr T Area() const;
    constexpr Vector<T, 2> Perp() const;
    constexpr Vector<T, 2> Norm() const;
    constexpr Vector<T, 2> Rotate(const T& theta, const Vector<T, 2>& origin = Vector<T, 2>::Zero()) const;
    constexpr Vector<T, 2> Rotate(const T& theta, const T& ox = T(0), const T& oy = T(0)) const;
    constexpr Matrix<T, 3, 3> ToShearMatrix() const;
    constexpr Matrix<T, 3, 3> ToTranslationMatrix() const;
    constexpr Matrix<T, 3, 3> ToScaleMatrix() const;
    template <typename F>
    constexpr operator Vector<F, 2>() const;
    constexpr T& operator[](const len_t& index);
    constexpr const T& operator[](const len_t& index) const;
    constexpr T* GetAddressOf();
    constexpr const T* GetAddressOf() const;
public:
    template <typename U>
    friend constexpr Matrix<U, 3, 3> ToShearMatrix(const Vector<U, 2>& v);
    template <typename U>
    friend constexpr Matrix<U, 3, 3> ToTranslationMatrix(const Vector<U, 2>& v);
    template <typename U>
    friend constexpr Matrix<U, 3, 3> ToScaleMatrix(const Vector<U, 2>& v);
    template <typename U>
    friend constexpr Vector<U, 2> Rotate(const T& theta, const Vector<U, 2>& pos, const Vector<U, 2>& origin);
};

template <typename T>
class Vector<T, 3>
{
public:
    union 
    {
        struct { T x, y, z; };
        struct { T r, g, b; };
        struct { T h, s, v; };
        struct 
        { 
            T roll;
            T pitch;
            T yaw; 
        };
        SWIZZLE2(T, x, y)
        SWIZZLE3(T, x, y, z)
        SWIZZLE3(T, r, g, b)
        SWIZZLE3(T, h, s, v)
    };
public:
    inline constexpr Vector<T, 3>& operator=(Vector<T, 3>&& v) = default;
    inline constexpr Vector<T, 3>& operator=(const Vector<T, 3>& v) = default;
    inline constexpr Vector(const Vector<T, 3>& v) = default;
    inline constexpr Vector(Vector<T, 3>&& v) = default;
    constexpr Vector<T, 3>& operator=(const T& scalar);
    constexpr explicit Vector(const T& scalar = T(0));
    constexpr Vector(const Vector<T, 2>& xy, const T& z = T(0));
    constexpr Vector(const T& x, const Vector<T, 2>& yz);
    constexpr Vector(const Vector<T, 4>& v);
    constexpr Vector(const T& x, const T& y, const T& z = T(0));
    constexpr Vector(const Vector<T, 1>& x, const Vector<T, 1>& y, const Vector<T, 1>& z);
    constexpr Vector(const Vector<T, 1>& x, const Vector<T, 2>& yz);
    constexpr Vector(const Vector<T, 2>& xy, const Vector<T, 1>& z);
    template <typename A>
    constexpr Vector(const Vector<A, 1>& v);
    template <typename A, typename B, typename = std::enable_if_t<std::is_arithmetic_v<B>>>
    constexpr Vector(const Vector<A, 2>& xy, const B& z = B(0)); 
    template <typename A>
    constexpr Vector(const Vector<A, 4>& v);
    template <typename A, typename B, typename = std::enable_if_t<std::is_arithmetic_v<A>>>
    constexpr Vector(const A& x, const Vector<B, 2>& yz);
    template <typename A, typename B, typename C>
    constexpr Vector(const A& x, const B& y, const C& z = C(0));
    template <typename A, typename B, typename C>
    constexpr Vector(const Vector<A, 1>& x, const Vector<B, 1>& y, const Vector<C, 1>& z); 
    template <typename A, typename B>
    constexpr Vector(const Vector<A, 1>& x, const Vector<B, 2>& yz);
    template <typename A, typename B>
    constexpr Vector(const Vector<A, 2>& xy, const Vector<B, 1>& z); 
    template <typename F, len_t S0, len_t S1, len_t S2>
    constexpr operator Swizzle<F, S0, S1, S2>() const;
public:
    static constexpr Vector<T, 3> FromTranslationMatrix(const Matrix<T, 4, 4>& mat);
    static constexpr Vector<T, 3> FromScaleMatrix(const Matrix<T, 4, 4>& mat);
    static constexpr Vector<T, 3> Random(const T& lo, const T& hi);
    static constexpr Vector<T, 3> Random(const Vector<T, 3>& lo, const Vector<T, 3>& hi);
    static constexpr Vector<T, 3> Zero();
    static constexpr Vector<T, 3> One();
    static constexpr Vector<T, 3> Right();
    static constexpr Vector<T, 3> Up();
    static constexpr Vector<T, 3> Forward();
    static constexpr Vector<T, 3> UnitX();
    static constexpr Vector<T, 3> UnitY();
    static constexpr Vector<T, 3> UnitZ();
public:
    template <len_t... Args>
    constexpr Vector<T, sizeof...(Args)> Swizzle() const;
    constexpr len_t Size() const;
    constexpr T Volume() const;
    constexpr T Mag2() const;
    constexpr T Mag() const;
    constexpr Vector<T, 3> Norm() const;
    constexpr Matrix<T, 4, 4> ToTranslationMatrix() const;
    constexpr Matrix<T, 4, 4> ToScaleMatrix() const;
    template <typename F> 
    constexpr operator Vector<F, 3>() const;
    constexpr T& operator[](const len_t& index);
    constexpr const T& operator[](const len_t& index) const;
    constexpr T* GetAddressOf();
    constexpr const T* GetAddressOf() const;
public:
    template <typename U>
    friend constexpr Matrix<U, 4, 4> ToTranslationMatrix(const Vector<U, 3>& vec);
    template <typename U>
    friend constexpr Matrix<U, 4, 4> ToScaleMatrix(const Vector<U, 3>& vec);
};

template <typename T>
class Vector<T, 4>
{
public:
    union
    {
        struct { T x, y, z, w; };
        struct { T r, g, b, a; };
        SWIZZLE2(T, x, y)
        SWIZZLE2(T, r, g)
        SWIZZLE3(T, x, y, z)
        SWIZZLE3(T, r, g, b)
        SWIZZLE4(T, x, y, z, w)
        SWIZZLE4(T, r, g, b, a)
    };
public:
    inline constexpr Vector<T, 4>& operator=(Vector<T, 4>&& v) = default;
    inline constexpr Vector<T, 4>& operator=(const Vector<T, 4>& v) = default;
    inline constexpr Vector(const Vector<T, 4>& v) = default;
    inline constexpr Vector(Vector<T, 4>&& v) = default;
    constexpr Vector<T, 4>& operator=(const T& scalar);
    constexpr explicit Vector(const T& scalar = T(0));
    constexpr Vector(const T& x, const Vector<T, 3>& yzw);
    constexpr Vector(const Vector<T, 2>& xy, const Vector<T, 2>& zw);
    constexpr Vector(const T& x, const Vector<T, 2>& yz, const T& w = T(0));
    constexpr Vector(const Vector<T, 2>& xy, const T& z = T(0), const T& w = T(0));
    constexpr Vector(const Vector<T, 3>& xyz, const T& w = T(0));
    constexpr Vector(const T& x, const T& y, const T& z = T(0), const T& w = T(0));
    constexpr Vector(const Vector<T, 1>& x, const Vector<T, 3>& yzw);
    constexpr Vector(const Vector<T, 1>& x, const Vector<T, 2>& yz, const Vector<T, 1>& w);
    constexpr Vector(const Vector<T, 2>& xy, const Vector<T, 1>& z, const Vector<T, 1>& w);
    constexpr Vector(const Vector<T, 3>& xyz, const Vector<T, 1>& w);
    constexpr Vector(const Vector<T, 1>& x, const Vector<T, 1>& y, const Vector<T, 1>& z, const Vector<T, 1>& w);
    template <typename A>
    constexpr Vector(const Vector<A, 1>& v);
    template <typename A, typename B, typename = std::enable_if_t<std::is_arithmetic_v<A>>>
    constexpr Vector(const A& x, const Vector<B, 3>& yzw);
    template <typename A, typename B>
    constexpr Vector(const Vector<A, 2>& xy, const Vector<B, 2>& zw); 
    template <typename A, typename B, typename C>
    constexpr Vector(const A& x, const Vector<B, 2>& yz, const C& w = C(0));
    template <typename A, typename B, typename C>
    constexpr Vector(const Vector<A, 2>& xy, const B& z = B(0), const C& w = C(0));
    template <typename A, typename B, typename = std::enable_if_t<std::is_arithmetic_v<B>>>
    constexpr Vector(const Vector<A, 3>& xyz, const B& w = B(0));
    template <typename A, typename B, typename C, typename D>
    constexpr Vector(const A& x, const B& y, const C& z = C(0), const D& w = D(0));
    template <typename A, typename B>
    constexpr Vector(const Vector<A, 1>& x, const Vector<B, 3>& yzw);
    template <typename A, typename B, typename C>
    constexpr Vector(const Vector<A, 1>& x, const Vector<B, 2>& yz, const Vector<C, 1>& w); 
    template <typename A, typename B, typename C>
    constexpr Vector(const Vector<A, 2>& xy, const Vector<B, 1>& z, const Vector<C, 1>& w);
    template <typename A, typename B>
    constexpr Vector(const Vector<A, 3>& xyz, const Vector<B, 1>& w);
    template <typename A, typename B, typename C, typename D>
    constexpr Vector(const Vector<A, 1>& x, const Vector<B, 1>& y, const Vector<C, 1>& z, const Vector<D, 1>& w);
    template <typename F, len_t S0, len_t S1, len_t S2, len_t S3>
    constexpr operator Swizzle<F, S0, S1, S2, S3>() const;
public:
    static constexpr Vector<T, 4> Random(const Vector<T, 4>& lo, const Vector<T, 4>& hi);
    static constexpr Vector<T, 4> Random(const T& lo, const T& hi);
    static constexpr Vector<T, 4> One();
    static constexpr Vector<T, 4> Zero();
    static constexpr Vector<T, 4> UnitX();
    static constexpr Vector<T, 4> UnitY();
    static constexpr Vector<T, 4> UnitZ();
    static constexpr Vector<T, 4> UnitW();
public:
    template <len_t... Args>
    constexpr Vector<T, sizeof...(Args)> Swizzle() const;
    constexpr len_t Size() const; 
    constexpr T Mag2() const;
    constexpr T Mag() const;
    constexpr Vector<T, 4> Norm() const;
    template <typename F> 
    constexpr operator Vector<F, 4>() const;
    constexpr T& operator[](const len_t& index);
    constexpr const T& operator[](const len_t& index) const;
    constexpr T* GetAddressOf();
    constexpr const T* GetAddressOf() const;
};

/*Vector type aliases*/
using bvec1 = Vector<bool, 1>;
using bvec2 = Vector<bool, 2>;
using bvec3 = Vector<bool, 3>;
using bvec4 = Vector<bool, 4>;

using vec1 = Vector<float, 1>;
using vec2 = Vector<float, 2>;
using vec3 = Vector<float, 3>;
using vec4 = Vector<float, 4>;

using dvec1 = Vector<double, 1>;
using dvec2 = Vector<double, 2>;
using dvec3 = Vector<double, 3>;
using dvec4 = Vector<double, 4>;

using ivec1 = Vector<int32_t, 1>;
using ivec2 = Vector<int32_t, 2>;
using ivec3 = Vector<int32_t, 3>;
using ivec4 = Vector<int32_t, 4>;

using ucvec1 = Vector<uint8_t, 1>;
using ucvec2 = Vector<uint8_t, 2>;
using ucvec3 = Vector<uint8_t, 3>;
using ucvec4 = Vector<uint8_t, 4>;

using usvec1 = Vector<uint16_t, 1>;
using usvec2 = Vector<uint16_t, 2>;
using usvec3 = Vector<uint16_t, 3>;
using usvec4 = Vector<uint16_t, 4>;

using uvec1 = Vector<uint32_t, 1>;
using uvec2 = Vector<uint32_t, 2>;
using uvec3 = Vector<uint32_t, 3>;
using uvec4 = Vector<uint32_t, 4>;

}; /*namespace linalg*/

namespace std
{
    template <typename T, len_t N>
    struct hash<linalg::Vector<T, N>>
    {
        size_t operator()(const linalg::Vector<T, N>&) const;
    };
};

#include "vector.inl"

#endif /*LINALG_VECTOR_HPP_*/