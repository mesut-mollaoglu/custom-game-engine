#include "quaternion.hpp"
#include "vector.hpp"
#include "utils.hpp"
#include "random.hpp"
#include <cmath>

template <typename T>
inline constexpr linalg::Quaternion<T>::Quaternion(const T &lhs, const Vector<T, 3> &rhs)
    : scalar(lhs), vec(rhs) {}

template <typename T>
inline constexpr linalg::Quaternion<T>::Quaternion(
    const T &w,
    const T &x,
    const T &y,
    const T &z)
    : w(w), x(x), y(y), z(z) {}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::Identity()
{
    return Quaternion<T>{T(1), Vector<T, 3>::Zero()};
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::Random(const linalg::Quaternion<T> &lo, const linalg::Quaternion<T> &hi)
{
    return {
        Random::Next(lo.w, hi.w),
        Random::Next(lo.x, hi.x),
        Random::Next(lo.y, hi.y),
        Random::Next(lo.z, hi.z)};
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::Random(const T &lo, const T &hi)
{
    return {
        Random::Next(lo, hi),
        Random::Next(lo, hi),
        Random::Next(lo, hi),
        Random::Next(lo, hi)};
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::Conjugate() const
{
    return {w, -vec};
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::Inverse() const
{
    const T mag = this->Mag2();
    if (mag == T(0))
        return {};
    return {w / mag, -vec / mag};
}

template <typename T>
inline constexpr T linalg::Quaternion<T>::Mag2() const
{
    return vec.Mag2() + w * w;
}

template <typename T>
inline constexpr T linalg::Quaternion<T>::Norm() const
{
    return std::sqrt(this->Mag2());
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::Normalize() const
{
    const T mag = this->Norm();
    return ((mag == T(0) || mag == T(1)) ? *this : *this / mag);
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Quaternion<T>::Rotate(const Vector<T, 3> &lhs) const
{
    return T(2) * Dot(vec, lhs) * vec + (w * w - vec.Mag2()) * lhs + T(2) * w * Cross(vec, lhs);
}

template <typename T>
inline constexpr T &linalg::Quaternion<T>::operator[](const len_t &index)
{
    switch (index)
    {
    case 0:
        return w;
    case 1:
        return x;
    case 2:
        return y;
    case 3:
        return z;
    default:
        throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline constexpr const T &linalg::Quaternion<T>::operator[](const len_t &index) const
{
    switch (index)
    {
    case 0:
        return w;
    case 1:
        return x;
    case 2:
        return y;
    case 3:
        return z;
    default:
        throw std::out_of_range("Index out of range!");
    }
}

template <typename T>
inline std::ostream &operator<<(std::ostream &os, const linalg::Quaternion<T> &quat)
{
    os << '{' << quat.w << ',' << quat.vec << '}';
    return os;
}

template <typename T>
inline std::istream &operator>>(std::istream &is, linalg::Quaternion<T> &quat)
{
    char c;
    while (is >> c)
    {
        if (c == '{')
            is >> quat.w;
        else if (c == ',')
            is >> quat.vec;
        else if (c == '}')
            return is;
    }
    return is;
}

template <typename T>
template <typename F>
inline constexpr linalg::Quaternion<T>::operator Quaternion<F>() const
{
    return {
        static_cast<F>(w),
        static_cast<Vector<F, 3>>(vec)};
}

template <typename T>
inline constexpr T *linalg::Quaternion<T>::GetAddressOf()
{
    return &(*this)[0];
}

template <typename T>
inline constexpr const T *linalg::Quaternion<T>::GetAddressOf() const
{
    return &(*this)[0];
}

template <typename T, typename U>
inline constexpr bool operator==(const linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return lhs.w == rhs.w && lhs.vec == rhs.vec;
}

template <typename T, typename U>
inline constexpr bool operator!=(const linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return !(lhs == rhs);
}

template <typename T, typename U>
inline constexpr auto operator*(const linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return linalg::Quaternion<decltype(lhs.w * rhs.w)>{
        lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z,
        lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y,
        lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x,
        lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w};
}

template <typename T, typename U>
inline constexpr auto operator/(const linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return lhs * rhs.Inverse();
}

template <typename T, typename U>
inline constexpr auto operator+(const linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return linalg::Quaternion<decltype(lhs.w + rhs.w)>{lhs.w + rhs.w, lhs.vec + rhs.vec};
}

template <typename T, typename U>
inline constexpr auto operator-(const linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return linalg::Quaternion<decltype(lhs.w - rhs.w)>{lhs.w - rhs.w, lhs.vec - rhs.vec};
}

template <typename T, typename U>
inline constexpr auto operator/(const linalg::Quaternion<T> &lhs, const U &rhs)
{
    return linalg::Quaternion<decltype(lhs.w / rhs)>{lhs.w / rhs, lhs.vec / rhs};
}

template <typename T, typename U>
inline constexpr auto operator*(const linalg::Quaternion<T> &lhs, const U &rhs)
{
    return linalg::Quaternion<decltype(lhs.w * rhs)>{lhs.w * rhs, lhs.vec * rhs};
}

template <typename T, typename U>
inline constexpr auto operator+(const linalg::Quaternion<T> &lhs, const U &rhs)
{
    return linalg::Quaternion<decltype(lhs.w + rhs)>{lhs.w + rhs, lhs.vec + rhs};
}

template <typename T, typename U>
inline constexpr auto operator-(const linalg::Quaternion<T> &lhs, const U &rhs)
{
    return linalg::Quaternion<decltype(lhs.w - rhs)>{lhs.w - rhs, lhs.vec - rhs};
}

template <typename T, typename U>
inline constexpr auto operator/(const T &lhs, const linalg::Quaternion<U> &rhs)
{
    return linalg::Quaternion<decltype(lhs / rhs.w)>{lhs / rhs.w, lhs / rhs.vec};
}

template <typename T, typename U>
inline constexpr auto operator*(const T &lhs, const linalg::Quaternion<U> &rhs)
{
    return linalg::Quaternion<decltype(lhs * rhs.w)>{lhs * rhs.w, lhs * rhs.vec};
}

template <typename T, typename U>
inline constexpr auto operator+(const T &lhs, const linalg::Quaternion<U> &rhs)
{
    return linalg::Quaternion<decltype(lhs + rhs.w)>{lhs + rhs.w, lhs + rhs.vec};
}

template <typename T, typename U>
inline constexpr auto operator-(const T &lhs, const linalg::Quaternion<U> &rhs)
{
    return linalg::Quaternion<decltype(lhs - rhs.w)>{lhs - rhs.w, lhs - rhs.vec};
}

template <typename T, typename U>
inline constexpr decltype(auto) operator+=(linalg::Quaternion<T> &lhs, const U &rhs)
{
    return lhs = lhs + rhs;
}

template <typename T, typename U>
inline constexpr decltype(auto) operator-=(linalg::Quaternion<T> &lhs, const U &rhs)
{
    return lhs = lhs - rhs;
}

template <typename T, typename U>
inline constexpr decltype(auto) operator*=(linalg::Quaternion<T> &lhs, const U &rhs)
{
    return lhs = lhs * rhs;
}

template <typename T, typename U>
inline constexpr decltype(auto) operator/=(linalg::Quaternion<T> &lhs, const U &rhs)
{
    return lhs = lhs / rhs;
}

template <typename T, typename U>
inline constexpr decltype(auto) operator+=(linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return lhs = lhs + rhs;
}

template <typename T, typename U>
inline constexpr decltype(auto) operator-=(linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return lhs = lhs - rhs;
}

template <typename T, typename U>
inline constexpr decltype(auto) operator*=(linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return lhs = lhs * rhs;
}

template <typename T, typename U>
inline constexpr decltype(auto) operator/=(linalg::Quaternion<T> &lhs, const linalg::Quaternion<U> &rhs)
{
    return lhs = lhs * rhs.Inverse();
}

template <typename T>
inline constexpr linalg::Quaternion<T> &operator++(linalg::Quaternion<T> &lhs)
{
    ++lhs.w;
    ++lhs.vec;
    return lhs;
}

template <typename T>
inline constexpr linalg::Quaternion<T> &operator--(linalg::Quaternion<T> &lhs)
{
    --lhs.w;
    --lhs.vec;
    return lhs;
}

template <typename T>
inline constexpr linalg::Quaternion<T> operator++(linalg::Quaternion<T> &lhs, int)
{
    const linalg::Quaternion<T> res = lhs;
    ++lhs;
    return res;
}

template <typename T>
inline constexpr linalg::Quaternion<T> operator--(linalg::Quaternion<T> &lhs, int)
{
    const linalg::Quaternion<T> res = lhs;
    --lhs;
    return res;
}

template <typename T>
inline constexpr linalg::Quaternion<T> operator-(const linalg::Quaternion<T> &lhs)
{
    return {-lhs.w, -lhs.vec};
}

template <typename T>
inline constexpr linalg::Quaternion<T> operator+(const linalg::Quaternion<T> &lhs)
{
    return lhs;
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::FromEulerAngles(const Vector<T, 3> &v)
{
    return linalg::Quaternion<T>::FromEulerAngles(v.roll, v.pitch, v.yaw);
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::FromEulerAngles(const T &roll, const T &pitch, const T &yaw)
{
    Quaternion<T> res;
    const T cr = std::cos(roll / T(2));
    const T sr = std::sin(roll / T(2));
    const T cp = std::cos(pitch / T(2));
    const T sp = std::sin(pitch / T(2));
    const T cy = std::cos(yaw / T(2));
    const T sy = std::sin(yaw / T(2));
    res.w = cr * cp * cy + sr * sp * sy;
    res.x = sr * cp * cy - cr * sp * sy;
    res.y = cr * sp * cy + sr * cp * sy;
    res.z = cr * cp * sy - sr * sp * cy;
    return res;
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::FromAxis(const Vector<T, 3> &axis, const T &theta)
{
    return linalg::Quaternion<T>::FromAxis(axis.x, axis.y, axis.z, theta);
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::FromAxis(const T &x, const T &y, const T &z, const T &theta)
{
    Quaternion<T> res;
    const T s = std::sin(theta / T(2));
    res.w = std::cos(theta / T(2));
    res.x = s * x;
    res.y = s * y;
    res.z = s * z;
    return res;
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::FromMatrix(const Matrix<T, 4, 4> &mat)
{
    Quaternion<T> res;
    res.w = std::sqrt(std::max(T(0), T(1) + mat[0][0] + mat[1][1] + mat[2][2])) / T(2);
    res.x = std::sqrt(std::max(T(0), T(1) + mat[0][0] - mat[1][1] - mat[2][2])) / T(2);
    res.y = std::sqrt(std::max(T(0), T(1) - mat[0][0] + mat[1][1] - mat[2][2])) / T(2);
    res.z = std::sqrt(std::max(T(0), T(1) - mat[0][0] - mat[1][1] + mat[2][2])) / T(2);
    res.x = std::copysign(res.x, mat[2][1] - mat[1][2]);
    res.y = std::copysign(res.y, mat[0][2] - mat[2][0]);
    res.z = std::copysign(res.z, mat[1][0] - mat[0][1]);
    return res;
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Quaternion<T>::ToEulerAngles() const
{
    return Vector<T, 3>{
        std::atan2(
            T(2) * (w * x + y * z),
            T(1) - T(2) * (x * x + y * y)),
        T(2) * std::atan2(
                   std::sqrt(T(1) + T(2) * (w * y - x * z)),
                   std::sqrt(T(1) - T(2) * (w * y - x * z))) -
            halfPi<T>,
        std::atan2(
            T(2) * (w * z + x * y),
            T(1) - T(2) * (y * y + z * z))};
}

template <typename T>
inline constexpr linalg::Matrix<T, 4, 4> linalg::Quaternion<T>::ToMatrix() const
{
    const T sx = x * x;
    const T sy = y * y;
    const T sz = z * z;
    const T sw = w * w;
    const T xy = x * y;
    const T zw = z * w;
    const T xw = w * x;
    const T yz = z * y;
    const T xz = z * x;
    const T yw = w * y;
    const T inv = T(1) / (sx + sy + sz + sw);
    return Matrix<T, 4, 4>{
        T(1) - T(2) * (sy + sz) * inv, T(2) * (xy - zw) * inv, T(2) * (xz + yw) * inv, T(0),
        T(2) * (xy + zw) * inv, T(1) - T(2) * (sx + sz) * inv, T(2) * (yz - xw) * inv, T(0),
        T(2) * (xz - yw) * inv, T(2) * (yz + xw) * inv, T(1) - T(2) * (sx + sy) * inv, T(0),
        T(0), T(0), T(0), T(1)};
}

template <typename T>
inline constexpr T linalg::Quaternion<T>::ToAxis(Vector<T, 3> &axis) const
{
    const T div = std::sqrt(T(1) - w * w);
    axis = vec / (div == T(0) ? Vector<T, 3>::Right() : div);
    return T(2) * std::acos(w);
}

template <typename T>
inline constexpr linalg::Quaternion<T> Slerp(
    const linalg::Quaternion<T> &lhs,
    const type_identity_t<linalg::Quaternion<T>> &rhs,
    const double t)
{
    const T ch = lhs.w * rhs.w + Dot(lhs.vec, rhs.vec);
    if (std::abs(ch) >= T(1))
    {
        return lhs;
    }
    const T ht = std::acos(ch);
    const T sh = std::sqrt(T(1) - ch * ch);
    if (std::abs(sh) == T(0))
    {
        return {
            lhs.w / T(2) + rhs.w / T(2),
            lhs.vec / T(2) + rhs.vec / T(2)};
    }
    const T ra = std::sin((1 - t) * ht) / sh;
    const T rb = std::sin(t * ht) / sh;
    return {
        lhs.w * ra + rhs.w * rb,
        lhs.vec * ra + rhs.vec * rb};
}

template <typename T>
inline constexpr linalg::Quaternion<T> linalg::Quaternion<T>::Slerp(
    const type_identity_t<Quaternion<T>> &lhs,
    const double t) const
{
    return Slerp(*this, lhs, t);
}

template <typename T>
inline size_t std::hash<linalg::Quaternion<T>>::operator()(const linalg::Quaternion<T> &qua) const
{
    return std::hash<const char *>()(reinterpret_cast<const char *>(qua.GetAddressOf()));
}