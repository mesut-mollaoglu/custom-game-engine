#include "matrix.hpp"
#include "vector.hpp"
#include <iostream>

extern template class linalg::Matrix<float, 3, 3>;
extern template class linalg::Matrix<float, 4, 4>;

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C>::Matrix(const T& lhs)
{
    for(len_t i = 0; i < C; i++)
        cols[i] = lhs;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C>::Matrix(const T(&lhs)[R * C])
{
    for(len_t i = 0; i < R; i++)
        for(len_t j = 0; j < C; j++)
            cols[j][i] = lhs[i * C + j];
}

template <typename T, len_t R, len_t C>
template <typename... Args, typename>
inline constexpr linalg::Matrix<T, R, C>::Matrix(const T& lhs, const Args&... args)
{
    const T arr[] = {lhs, static_cast<T>(args)...};
    for(len_t i = 0; i < R; i++)
        for(len_t j = 0; j < C; j++)
            cols[j][i] = arr[i * C + j];
}

template <typename T, len_t R, len_t C>
template <typename... Args, typename>
inline constexpr linalg::Matrix<T, R, C>::Matrix(const Vector<T, C>& lhs, const Vector<Args, C>&... args)
{
    const Vector<T, C> arr[] = {lhs, static_cast<Vector<T, C>>(args)...};
    for(len_t i = 0; i < R; i++)
        SetRow(i, arr[i]);
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M>
inline constexpr linalg::Matrix<T, R, C>::Matrix(const Matrix<T, N, M>& lhs)
{
    for(len_t i = 0; i < R; i++)
        for(len_t j = 0; j < C; j++)
            cols[j][i] = (i < N && j < M) ? lhs[j][i] : (T)(i == j && R == C);
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Identity()
{
    Matrix<T, R, C> res;
    for(len_t i = 0; i < R; i++)
        res[i][i] = T(1);
    return res;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Zero()
{
    return Matrix<T, R, C>{T(0)};
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Random(const T& lo, const T& hi)
{
    Matrix<T, R, C> res;
    for(len_t i = 0; i < R; i++)
        for(len_t j = 0; j < C; j++)
            res[j][i] = Random::Next(lo, hi);
    return res;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Random(const linalg::Matrix<T, R, C>& lo, const linalg::Matrix<T, R, C>& hi)
{
    Matrix<T, R, C> res;
    for(len_t i = 0; i < R; i++)
        for(len_t j = 0; j < C; j++)
            res[j][i] = Random::Next(lo[j][i], hi[j][i]);
    return res;
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Perspective(const T& aspect, const T& fov, const T& near, const T& far)
{
    const T half_fov = std::tan(Deg2Rad(fov) / T(2));
    return Matrix<T, 4, 4>
    {
        T(1) / (aspect * half_fov), T(0), T(0), T(0),
        T(0), T(1) / (half_fov), T(0), T(0),
        T(0), T(0), (near + far) / (near - far), (T(2) * far * near) / (near - far),
        T(0), T(0), T(-1), T(0)
    };
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Orthographic(const T& right, const T& left, const T& bottom, const T& top, const T& near, const T& far)
{
    return Matrix<T, 4, 4>
    {
        T(2) / (right - left), T(0), T(0), (right + left) / (left - right),
        T(0), T(2) / (top - bottom), T(0), (top + bottom) / (bottom - top),
        T(0), T(0), T(2) / (near - far), (far + near) / (near - far),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::LookAt(const Vector<T, 3>& eye, const Vector<T, 3>& center, const Vector<T, 3>& up)
{
    const Vector<T, 3> en = (center - eye).Norm();
    Vector<T, 3> cn = up.Norm();
    const Vector<T, 3> un = Cross(en, cn).Norm();
    cn = Cross(un, en);
    return Matrix<T, 4, 4>
    {
        un.x, un.y, un.z, -Dot(un, eye),
        cn.x, cn.y, cn.z, -Dot(cn, eye),
        -en.x, -en.y, -en.z, Dot(en, eye),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::RotationX(const T& theta)
{
    return Matrix<T, 4, 4>
    {
        T(1), T(0), T(0), T(0),
        T(0), std::cos(theta), -std::sin(theta), T(0),
        T(0), std::sin(theta), std::cos(theta), T(0),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::RotationY(const T& theta)
{
    return Matrix<T, 4, 4>
    {
        std::cos(theta), T(0), std::sin(theta), T(0),
        T(0), T(1), T(0), T(0),
        -std::sin(theta), T(0), std::cos(theta), T(0),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::RotationZ(const T& theta)
{
    return Matrix<T, 4, 4>
    {
        std::cos(theta), -std::sin(theta), T(0), T(0),
        std::sin(theta), std::cos(theta), T(0), T(0),
        T(0), T(0), T(1), T(0),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::RotationFromEulerAngles(const T& r, const T& p, const T& y)
{
    const T cr = std::cos(r);
    const T sr = std::sin(r);
    const T cp = std::cos(p);
    const T sp = std::sin(p);
    const T cy = std::cos(y);
    const T sy = std::sin(y);
    return Matrix<T, 4, 4>
    {
        cp * cy, sr * sp * cy - sy * cr, cr * sp * cy + sr * sy, T(0),
        cp * sy, sr * sp * sy + cr * cy, cr * sp * sy - sr * cy, T(0),
        -sp, sr * cp, cr * cp, T(0),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::RotationFromEulerAngles(const Vector<T, 3>& v)
{
    return Matrix<T, R, C>::RotationFromEulerAngles(v.roll, v.pitch, v.yaw);
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::RotationFromAxis(const T& theta, const Vector<T, 3>& axis)
{
    return Matrix<T, R, C>::RotationFromAxis(theta, axis.x, axis.y, axis.z);
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::RotationFromAxis(const T& theta, const T& x, const T& y, const T& z)
{
    const T c = std::cos(theta);
    const T s = std::sin(theta);
    const Vector<T, 3> norm = axis.Norm();
    const Vector<T, 3> vec = {
        x * (1 - c),
        y * (1 - c),
        z * (1 - c)
    }; 
    return Matrix<T, 4, 4>
    {
        c + vec.x * norm.x, vec.y * norm.x - s * norm.z, vec.z * norm.x + s * norm.y, T(0),
        vec.x * norm.y + s * norm.z, c + vec.y * norm.y, vec.z * norm.y - s * norm.x, T(0),
        vec.x * norm.z - s * norm.y, vec.y * norm.z + s * norm.x, c + vec.z * norm.z, T(0),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T, len_t R, len_t C>
inline constexpr const linalg::Vector<T, C> linalg::Matrix<T, R, C>::GetRow(const len_t& lhs) const
{
    if(CheckIndex(lhs, R))
    {
        Vector<T, C> res;
        for(len_t i = 0; i < C; i++) 
            res[i] = cols[i][lhs];
        return res;
    }
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t R, len_t C>
inline constexpr const linalg::Vector<T, R>& linalg::Matrix<T, R, C>::GetColumn(const len_t& lhs) const
{
    if(CheckIndex(lhs, C))
        return cols[lhs];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t R, len_t C>
inline constexpr void linalg::Matrix<T, R, C>::SetRow(const len_t& lhs, const Vector<T, C>& rhs) 
{
    if(CheckIndex(lhs, R))
        for(len_t i = 0; i < C; i++) 
            cols[i][lhs] = rhs[i];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t R, len_t C>
inline constexpr void linalg::Matrix<T, R, C>::SetColumn(const len_t& lhs, const Vector<T, R>& rhs)
{
    if(CheckIndex(lhs, C))
        cols[lhs] = rhs;
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, C, R> linalg::Matrix<T, R, C>::Transpose() const
{
    Matrix<T, C, R> res;
    for(len_t i = 0; i < C; i++)
        res.SetRow(i, GetColumn(i));
    return res;
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Inverse() const
{
    Matrix<T, R, C> temp = *this;
    Matrix<T, R, C> res = linalg::Matrix<T, R, C>::Identity();
    for(len_t i = 0; i < R; i++)
    {
        const T div = temp[i][i];
        res.SetColumn(i, res.GetColumn(i) / div);
        temp.SetRow(i, temp.GetRow(i) / div);
        for(len_t j = 0; j < R; j++)
        {
            if(i != j)
            {
                const T mul = temp[i][j];
                res.SetColumn(j, res.GetColumn(j) - (res.GetColumn(i) * mul));
                temp.SetRow(j, temp.GetRow(j) - (temp.GetRow(i) * mul));
            }
        }
    }
    return res.Transpose();
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Matrix<T, R, C> linalg::Matrix<T, R, C>::Pow(const len_t& lhs) const
{
    if(lhs == 0)
        return Matrix<T, R, C>::Identity();
    else if(lhs == 1)
        return *this;
    else 
    {
        Matrix<T, R, C> res = *this;
        for(len_t j = 1; j < lhs; j++)
            res *= (*this);
        return res;
    }
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr T linalg::Matrix<T, R, C>::Determinant() const
{
    T res = T(1);
    Matrix<T, R, C> temp = *this;
    for(len_t i = 0; i < R; i++)
    {
        const T div = temp[i][i];
        for(len_t j = i + 1; j < R; j++)
        {
            const T mul = temp[i][j];
            temp.SetRow(j, temp.GetRow(j) - (temp.GetRow(i) / div * mul));
        }
    }
    for(len_t i = 0; i < R; i++)
    {
        res *= temp[i][i];
    }
    return res;
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr linalg::Vector<T, 3> linalg::Matrix<T, R, C>::ToEulerAngles() const
{
    //TODO
    return Vector<T, 3>::Zero();
}

template <typename T, len_t R, len_t C>
template <len_t N, len_t M, typename>
inline constexpr T linalg::Matrix<T, R, C>::ToAxis(Vector<T, 3>& axis) const
{
    //TODO
    return T(0);
}

template <typename T, len_t R, len_t C>
template <typename F> 
inline constexpr linalg::Matrix<T, R, C>::operator Matrix<F, R, C>() const
{
    Matrix<F, R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = static_cast<Vector<F, R>>(cols[i]);
    return res;
}

template <typename T, len_t R, len_t C>
inline constexpr const linalg::Vector<T, R>& linalg::Matrix<T, R, C>::operator[](const len_t& index) const
{
    if(CheckIndex(index, C))
        return cols[index];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Vector<T, R>& linalg::Matrix<T, R, C>::operator[](const len_t& index)
{
    if(CheckIndex(index, C))
        return cols[index];
    else
        throw std::out_of_range("Index out of range!");
}

template <typename T, len_t R, len_t C>
inline constexpr T& linalg::Matrix<T, R, C>::operator()(const len_t& i, const len_t& j)
{
    return (*this)[i][j];
}

template <typename T, len_t R, len_t C>
inline constexpr const T& linalg::Matrix<T, R, C>::operator()(const len_t& i, const len_t& j) const
{
    return (*this)[i][j];
}

template <typename T, len_t R, len_t C>
inline constexpr T* linalg::Matrix<T, R, C>::GetAddressOf()
{
    return &(*this)[0][0];
}

template <typename T, len_t R, len_t C>
inline constexpr const T* linalg::Matrix<T, R, C>::GetAddressOf() const
{
    return &(*this)[0][0];
}

template <typename T, typename U, len_t R, len_t C, len_t N>
inline constexpr auto operator*(const linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, C, N>& rhs)
{
    linalg::Matrix<decltype(lhs[0][0] * rhs[0][0]), R, N> res;
    for(len_t i = 0; i < N; i++)
        for(len_t j = 0; j < R; j++)
            res[i][j] = Dot(lhs.GetRow(j), rhs.GetColumn(i));
    return res;
}

template <typename T, typename U, len_t R, len_t C, len_t N>
inline constexpr decltype(auto) operator*=(linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, C, N>& rhs)
{
    return lhs = lhs * rhs;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator*=(linalg::Matrix<T, R, C>& lhs, const linalg::Vector<U, C>& rhs)
{
    return lhs = lhs * rhs;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator/(const linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, C, C>& rhs)
{
    return lhs * rhs.Inverse();
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator/=(linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, C, C>& rhs)
{
    return lhs = lhs * rhs.Inverse();
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator*(const linalg::Matrix<T, R, C>& lhs, const linalg::Vector<U, C>& rhs)
{
    linalg::Vector<decltype(lhs[0][0] * rhs[0]), R> res;
    for(len_t i = 0; i < R; i++)
        res[i] = Dot(lhs.GetRow(i), rhs);
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator*(const linalg::Vector<T, R>& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    linalg::Vector<decltype(lhs[0] * rhs[0][0]), C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = Dot(lhs, rhs[i]);
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator+(const linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    linalg::Matrix<decltype(lhs[0][0] + rhs[0][0]), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs[i] + rhs[i];
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator+=(linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    for(len_t i = 0; i < C; i++)
        lhs[i] += rhs[i];
    return lhs;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator-(const linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    linalg::Matrix<decltype(lhs[0][0] - rhs[0][0]), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs[i] - rhs[i];
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator-=(linalg::Matrix<T, R, C>& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    for(len_t i = 0; i < C; i++)
        lhs[i] -= rhs[i];
    return lhs;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator+(const linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    linalg::Matrix<decltype(lhs[0][0] + rhs), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs[i] + rhs;
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator-(const linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    linalg::Matrix<decltype(lhs[0][0] - rhs), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs[i] - rhs;
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator/(const linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    linalg::Matrix<decltype(lhs[0][0] / rhs), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs[i] / rhs;
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator*(const linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    linalg::Matrix<decltype(lhs[0][0] * rhs), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs[i] * rhs;
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator+(const T& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    linalg::Matrix<decltype(lhs + rhs[0][0]), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs + rhs[i];
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator-(const T& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    linalg::Matrix<decltype(lhs - rhs[0][0]), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs - rhs[i];
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator/(const T& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    linalg::Matrix<decltype(lhs / rhs[0][0]), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs / rhs[i];
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr auto operator*(const T& lhs, const linalg::Matrix<U, R, C>& rhs)
{
    linalg::Matrix<decltype(lhs * rhs[0][0]), R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = lhs * rhs[i];
    return res;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator+=(linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    for(len_t i = 0; i < C; i++)
        lhs[i] += rhs;
    return lhs;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator-=(linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    for(len_t i = 0; i < C; i++)
        lhs[i] -= rhs;
    return lhs;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator/=(linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    for(len_t i = 0; i < C; i++)
        lhs[i] /= rhs;
    return lhs;
}

template <typename T, typename U, len_t R, len_t C>
inline constexpr decltype(auto) operator*=(linalg::Matrix<T, R, C>& lhs, const U& rhs)
{
    for(len_t i = 0; i < C; i++)
        lhs[i] *= rhs;
    return lhs;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C>& operator++(linalg::Matrix<T, R, C>& lhs)
{
    for(len_t i = 0; i < C; i++)
        ++lhs[i];
    return lhs;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C>& operator--(linalg::Matrix<T, R, C>& lhs)
{
    for(len_t i = 0; i < C; i++)
        --lhs[i];
    return lhs;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C> operator++(linalg::Matrix<T, R, C>& lhs, int)
{
    const linalg::Matrix<T, R, C> res = lhs;
    ++lhs;
    return res;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C> operator--(linalg::Matrix<T, R, C>& lhs, int)
{
    const linalg::Matrix<T, R, C> res = lhs;
    --lhs;
    return res;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C> operator-(const linalg::Matrix<T, R, C>& lhs)
{
    linalg::Matrix<T, R, C> res;
    for(len_t i = 0; i < C; i++)
        res[i] = -lhs[i];
    return res;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Matrix<T, R, C>& operator+(const linalg::Matrix<T, R, C>& lhs)
{
    return lhs;
}

template <typename T, len_t R, len_t C>
inline std::ostream& operator<<(std::ostream& os, const linalg::Matrix<T, R, C>& mat)
{
    for(len_t i = 0; i < R; i++)
        os << mat.GetRow(i);
    return os;
}

template <typename T, len_t R, len_t C>
inline std::istream& operator>>(std::istream& is, linalg::Matrix<T, R, C>& mat)
{
    linalg::Vector<T, C> vec;
    for(len_t i = 0; i < R; i++)
    {
        is >> vec;
        mat.SetRow(i, vec);
    }
    return is;
}

template <typename T, len_t R, len_t C>
inline constexpr linalg::Vector<T, 3> ToEulerAngles(const linalg::Matrix<T, R, C>& mat)
{
    return mat.ToEulerAngles();
}

template <typename T, len_t R, len_t C>
inline constexpr T ToAxis(const linalg::Matrix<T, R, C>& mat, linalg::Vector<T, 3>& vec)
{
    return mat.ToAxis(vec);
}

template <typename T, len_t R, len_t C>
inline size_t std::hash<linalg::Matrix<T, R, C>>::operator()(const linalg::Matrix<T, R, C>& mat) const
{
    return std::hash<const char*>()(reinterpret_cast<const char*>(mat.GetAddressOf()));
}