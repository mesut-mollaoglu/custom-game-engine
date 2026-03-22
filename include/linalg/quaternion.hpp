#ifndef LINALG_QUATERNION_HPP_
#define LINALG_QUATERNION_HPP_

#include "vector.hpp"
#include <iosfwd>

template <typename T>
struct type_identity;

namespace linalg
{
    template <typename, len_t, len_t>
    class Matrix;

    template <typename>
    struct type_identity_t;

    template <typename T>
    class Quaternion
    {
    public:
        union
        {
            struct
            {
                T w, x, y, z;
            };
            struct
            {
                T scalar;
                Vector<T, 3> vec;
            };
        };

    public:
        inline constexpr Quaternion &operator=(Quaternion &&) = default;
        inline constexpr Quaternion &operator=(const Quaternion &) = default;
        inline constexpr Quaternion(const Quaternion &) = default;
        inline constexpr Quaternion(Quaternion &&) = default;
        constexpr Quaternion(const T &lhs = T(1), const Vector<T, 3> &rhs = Vector<T, 3>::Zero());
        constexpr Quaternion(const T &, const T &, const T &, const T &);

    public:
        static constexpr Quaternion<T> Identity();
        static constexpr Quaternion<T> Random(const Quaternion<T> &, const Quaternion<T> &);
        static constexpr Quaternion<T> Random(const T &, const T &);

    public:
        constexpr Quaternion<T> Conjugate() const;
        constexpr Quaternion<T> Inverse() const;
        constexpr T Mag2() const;
        constexpr T Norm() const;
        constexpr Quaternion<T> Normalize() const;
        constexpr Vector<T, 3> Rotate(const Vector<T, 3> &) const;
        constexpr T &operator[](const len_t &);
        constexpr const T &operator[](const len_t &) const;
        template <typename F>
        constexpr operator Quaternion<F>() const;
        constexpr T *GetAddressOf();
        constexpr const T *GetAddressOf() const;

    public:
        template <typename U>
        friend std::istream &operator>>(std::istream &, Quaternion<U> &);
        template <typename U>
        friend std::ostream &operator<<(std::ostream &, const Quaternion<T> &);
        template <typename Q, typename U>
        friend constexpr bool operator==(const Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr bool operator!=(const Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator*(const Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator/(const Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator+(const Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator-(const Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator/(const Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr auto operator*(const Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr auto operator+(const Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr auto operator-(const Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr auto operator/(const Q &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator*(const Q &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator+(const Q &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr auto operator-(const Q &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator+=(Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator-=(Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator*=(Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator/=(Quaternion<Q> &, const U &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator+=(Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator-=(Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator*=(Quaternion<Q> &, const Quaternion<U> &);
        template <typename Q, typename U>
        friend constexpr decltype(auto) operator/=(Quaternion<Q> &, const Quaternion<U> &);
        template <typename U>
        friend constexpr Quaternion<U> &operator++(Quaternion<U> &);
        template <typename U>
        friend constexpr Quaternion<U> &operator--(Quaternion<U> &);
        template <typename U>
        friend constexpr Quaternion<U> operator++(Quaternion<U> &, int);
        template <typename U>
        friend constexpr Quaternion<U> operator--(Quaternion<U> &, int);
        template <typename U>
        friend constexpr Quaternion<U> operator-(const Quaternion<U> &);
        template <typename U>
        friend constexpr Quaternion<U> operator+(const Quaternion<U> &);

    public:
        static constexpr Quaternion<T> FromEulerAngles(const Vector<T, 3> &);
        static constexpr Quaternion<T> FromEulerAngles(const T &, const T &, const T &);
        static constexpr Quaternion<T> FromAxis(const Vector<T, 3> &, const T &);
        static constexpr Quaternion<T> FromAxis(const T &, const T &, const T &, const T &);
        static constexpr Quaternion<T> FromMatrix(const Matrix<T, 4, 4> &);

    public:
        constexpr Vector<T, 3> ToEulerAngles() const;
        constexpr Matrix<T, 4, 4> ToMatrix() const;
        constexpr T ToAxis(Vector<T, 3> &axis) const;

    public:
        template <typename U>
        friend constexpr Quaternion<U> Slerp(const Quaternion<U> &, const type_identity_t<Quaternion<U>> &, const double);
        constexpr Quaternion<T> Slerp(const type_identity_t<Quaternion<T>> &, const double) const;
    };

    /*Quaternion type aliases*/
    using quat = Quaternion<float>;
    using dquat = Quaternion<double>;

}; /*namespace linalg*/

namespace std
{
    template <typename T>
    struct hash<linalg::Quaternion<T>>
    {
        size_t operator()(const linalg::Quaternion<T> &) const;
    };
};

#include "quaternion.inl"

#endif /*LINALG_QUATERNION_HPP_*/