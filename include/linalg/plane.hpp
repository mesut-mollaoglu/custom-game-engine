#ifndef LINALG_PLANE_HPP_
#define LINALG_PLANE_HPP_

#include "config.hpp"

namespace linalg
{
    /*forward declarations*/
    template <typename, len_t, typename = void>
    class Vector;
    template <typename, len_t>
    class BoundingBox;
    template <typename, len_t>
    class BoundingSphere;
    template <typename, len_t, len_t>
    class Matrix;

    enum class Intersection : uint8_t
    {
        INTERSECTS = 1u,
        BACK = 2u,
        FRONT = 3u
    };
    /*plane definition*/
    template <typename T>
    class Plane
    {
    public:
        Vector<T, 3> normal;
        T distance;
    public:
        inline constexpr Plane& operator=(Plane&& plane) = default;
        inline constexpr Plane& operator=(const Plane& plane) = default;
        inline constexpr Plane(const Plane& plane) = default;
        inline constexpr Plane(Plane&& plane) = default;
        constexpr Plane(const Vector<T, 3>& normal = Vector<T, 3>::Zero(),
            const T& distance = T(0));
        constexpr Plane(const Vector<T, 3>& pos, const Vector<T, 3>& norm);
        constexpr Plane(const Vector<T, 4>& vec);
    public:
        constexpr Intersection Intersects(const BoundingBox<T, 3>& box) const;
        constexpr Intersection Intersects(const BoundingSphere<T, 3>& sphere) const;
        constexpr Intersection Intersects(const Vector<T, 3>& point) const;
        constexpr Vector<T, 3> IntersectionPoint(const Vector<T, 3>& start, const Vector<T, 3>& end, T& t) const;
        constexpr Intersection Intersects(const Plane<T>& plane);
        constexpr T Distance(const Vector<T, 3>& point) const;
        constexpr Plane<T> Norm() const;
    public:
        template <typename U>
        friend constexpr Plane<U> operator*=(Plane<U>& lhs, const Matrix<U, 4, 4>& rhs);
        template <typename U>
        friend constexpr Plane<U> operator*(const Plane<U>& lhs, const Matrix<U, 4, 4>& rhs);
    };
    template <typename T>
    constexpr Vector<T, 3> GetPlaneIntersectionPoint(const Plane<T>& p0, const Plane<T>& p1, const Plane<T>& p2);
}; /*namespace linalg*/

#include "plane.inl"

#endif /*LINALG_PLANE_HPP_*/