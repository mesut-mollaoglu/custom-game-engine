#ifndef LINALG_MATRIX_HPP_
#define LINALG_MATRIX_HPP_

#include "config.hpp"
#include <iosfwd>
#include <type_traits>

namespace linalg
{
/*forward declarations*/
template <typename, len_t, typename>
class Vector;

/*matrix definition*/
template <typename T, len_t R, len_t C> 
class Matrix
{
private:
    Vector<T, R> cols[C];
public:
    inline constexpr Matrix& operator=(const Matrix& lhs) = default;
    inline constexpr Matrix& operator=(Matrix&& lhs) = default;
    inline constexpr Matrix(const Matrix& lhs) = default;
    inline constexpr Matrix(Matrix&& lhs) = default;
    constexpr explicit Matrix(const T& lhs = T(0));
    constexpr Matrix(const T(&lhs)[R * C]);
    template <typename... Args, typename = std::enable_if_t<(std::is_arithmetic_v<Args> && ...) && sizeof...(Args) + 1 == R * C>> 
    constexpr Matrix(const T& lhs, const Args&... args);
    template <typename... Args, typename = std::enable_if_t<sizeof...(Args) + 1 == R>>
    constexpr Matrix(const Vector<T, C>& lhs, const Vector<Args, C>&... args);
    template <len_t N, len_t M>
    constexpr Matrix(const Matrix<T, N, M>& lhs);
public:
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == M>>
    static constexpr Matrix<T, R, C> Identity();
    static constexpr Matrix<T, R, C> Zero();
    static constexpr Matrix<T, R, C> Random(const T& lo, const T& hi);
    static constexpr Matrix<T, R, C> Random(const Matrix<T, R, C>& lo, const Matrix<T, R, C>& hi);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> Perspective(const T& aspect, const T& fov, const T& near, const T& far);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> Orthographic(const T& right, const T& left, const T& bottom, const T& top, const T& near, const T& far);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> LookAt(const Vector<T, 3>& eye, const Vector<T, 3>& center, const Vector<T, 3>& up);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> RotationX(const T& theta);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> RotationY(const T& theta);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> RotationZ(const T& theta);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> RotationFromEulerAngles(const Vector<T, 3>& v);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> RotationFromEulerAngles(const T& r, const T& p, const T& y);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> RotationFromAxis(const T& theta, const T& x, const T& y, const T& z);
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    static constexpr Matrix<T, R, C> RotationFromAxis(const T& theta, const Vector<T, 3>& axis);
public:
    constexpr const Vector<T, C> GetRow(const len_t& lhs) const;
    constexpr const Vector<T, R>& GetColumn(const len_t& lhs) const;
    constexpr void SetRow(const len_t& lhs, const Vector<T, C>& rhs);
    constexpr void SetColumn(const len_t& lhs, const Vector<T, R>& rhs);
    constexpr Matrix<T, C, R> Transpose() const;
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == M>>
    constexpr Matrix<T, R, C> Inverse() const;
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == M>>
    constexpr Matrix<T, R, C> Pow(const len_t& lhs) const;
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == M>>
    constexpr T Determinant() const;
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    constexpr Vector<T, 3> ToEulerAngles() const;
    template <len_t N = R, len_t M = C, typename = std::enable_if_t<N == 4 && M == 4>>
    constexpr T ToAxis(Vector<T, 3>& axis) const;
    template <typename F> 
    constexpr operator Matrix<F, R, C>() const;
    constexpr const Vector<T, R>& operator[](const len_t& index) const;
    constexpr Vector<T, R>& operator[](const len_t& index);
    constexpr T& operator()(const len_t& i, const len_t& j);
    constexpr const T& operator()(const len_t& i, const len_t& j) const;
    constexpr T* GetAddressOf();
    constexpr const T* GetAddressOf() const;
public:
    template <typename Q, typename U, len_t X, len_t Y, len_t N>
    friend constexpr auto operator*(const Matrix<Q, X, Y>& lhs, const Matrix<U, Y, N>& rhs);
    template <typename Q, typename U, len_t X, len_t Y, len_t N>
    friend constexpr decltype(auto) operator*=(Matrix<Q, X, Y>& lhs, const Matrix<U, Y, N>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator*=(Matrix<Q, X, Y>& lhs, const Vector<U, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator/(const Matrix<Q, X, Y>& lhs, const Matrix<U, Y, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator/=(Matrix<Q, X, Y>& lhs, const Matrix<U, Y, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator*(const Matrix<Q, X, Y>& lhs, const Vector<U, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator*(const Vector<Q, X>& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator+(const Matrix<Q, X, Y>& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator+=(Matrix<Q, X, Y>& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator-(const Matrix<Q, X, Y>& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator-=(Matrix<Q, X, Y>& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator+(const Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator-(const Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator/(const Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator*(const Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator+(const Q& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator-(const Q& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator/(const Q& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr auto operator*(const Q& lhs, const Matrix<U, X, Y>& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator+=(Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator-=(Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator/=(Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename Q, typename U, len_t X, len_t Y>
    friend constexpr decltype(auto) operator*=(Matrix<Q, X, Y>& lhs, const U& rhs);
    template <typename U, len_t N, len_t M>
    friend constexpr Matrix<U, N, M>& operator++(Matrix<U, N, M>& lhs);
    template <typename U, len_t N, len_t M>
    friend constexpr Matrix<U, N, M>& operator--(Matrix<U, N, M>& lhs);
    template <typename U, len_t N, len_t M>
    friend constexpr Matrix<U, N, M> operator++(Matrix<U, N, M>& lhs, int);
    template <typename U, len_t N, len_t M>
    friend constexpr Matrix<U, N, M> operator--(Matrix<U, N, M>& lhs, int);
    template <typename U, len_t N, len_t M>
    friend constexpr Matrix<U, N, M> operator-(const Matrix<U, N, M>& lhs);
    template <typename U, len_t N, len_t M>
    friend constexpr Matrix<U, N, M>& operator+(const Matrix<U, N, M>& lhs);
    template <typename U, len_t N, len_t M>
    friend std::ostream& operator<<(std::ostream& os, const Matrix<U, N, M>& mat);
    template <typename U, len_t N, len_t M>
    friend std::istream& operator>>(std::istream& is, Matrix<U, N, M>& mat);
public:
    template <typename U, len_t N, len_t M>
    friend constexpr Vector<U, 3> ToEulerAngles(const Matrix<U, N, M>& mat);
    template <typename U, len_t N, len_t M>
    friend constexpr U ToAxis(const Matrix<U, N, M>& mat, Vector<U, 3>& vec);
};

/*Matrix type aliases*/
using mat2 = Matrix<float, 2, 2>;
using mat3 = Matrix<float, 3, 3>;
using mat4 = Matrix<float, 4, 4>;

using dmat2 = Matrix<double, 2, 2>;
using dmat3 = Matrix<double, 3, 3>;
using dmat4 = Matrix<double, 4, 4>;

}; /*namespace linalg*/

namespace std
{
    template <typename T, len_t R, len_t C>
    struct hash<linalg::Matrix<T, R, C>>
    {
        size_t operator()(const linalg::Matrix<T, R, C>&) const;
    };
};

#include "matrix.inl"

#endif /*LINALG_MATRIX_HPP_*/