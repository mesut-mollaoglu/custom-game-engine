#include "plane.hpp"
#include "vector.hpp"

template <typename T>
inline constexpr linalg::Plane<T>::Plane(
    const Vector<T, 3>& normal,
    const T& distance)
: normal(normal), distance(distance) {}

template <typename T>
inline constexpr linalg::Plane<T>::Plane(const Vector<T, 3>& pos, const Vector<T, 3>& norm) : normal(norm.Norm()), distance(Dot(normal, pos)) {}

template <typename T>
inline constexpr linalg::Plane<T>::Plane(const Vector<T, 4>& vec) : normal(vec.xyz), distance(vec.w) {}

template <typename T>
inline constexpr linalg::Intersection linalg::Plane<T>::Intersects(const BoundingBox<T, 3>& box) const
{
    //TODO
    return Intersection::INTERSECTS;
}

template <typename T>
inline constexpr linalg::Intersection linalg::Plane<T>::Intersects(const BoundingSphere<T, 3>& sphere) const
{
    const T d = Distance(sphere.pos);
    if(abs(d) <= sphere.radius)
        return Intersection::INTERSECTS;
    else if(d > T(0))
        return Intersection::FRONT;
    else
        return Intersection::BACK;
}

template <typename T>
inline constexpr linalg::Intersection linalg::Plane<T>::Intersects(const Vector<T, 3>& point) const
{
    const T d = Distance(point);
    if(d < T(0))
        return Intersection::BACK;
    else if(d > T(0))
        return Intersection::FRONT;
    else
        return Intersection::INTERSECTS;
}

template <typename T>
inline constexpr linalg::Vector<T, 3> linalg::Plane<T>::IntersectionPoint(
    const Vector<T, 3>& start,
    const Vector<T, 3>& end,
    T& t) const
{
    const Vector<T, 3> diff = end - start;
    t = (-distance - Dot(start, normal)) / (Dot(diff, normal));
    return start + diff * t;
}

template <typename T>
inline constexpr linalg::Intersection linalg::Plane<T>::Intersects(const Plane<T>& plane)
{
    //TODO
    return Intersection::INTERSECTS;
}

template <typename T>
inline constexpr T linalg::Plane<T>::Distance(const Vector<T, 3>& point) const
{
    return Dot(normal, point) + distance;
}

template <typename T>
inline constexpr linalg::Plane<T> linalg::Plane<T>::Norm() const
{
    const T mag = normal.Mag();
    return {(mag == T(0) || mag == T(1)) ? *this : Plane<T>{normal / mag, distance / mag}};
}

template <typename T>
inline constexpr linalg::Plane<T> operator*=(linalg::Plane<T>& lhs, const linalg::Matrix<T, 4, 4>& rhs)
{
    lhs = lhs * rhs;
    return lhs;
}

template <typename T>
inline constexpr linalg::Plane<T> operator*(const linalg::Plane<T>& lhs, const linalg::Matrix<T, 4, 4>& rhs)
{
    const Vector<T, 4> p = rhs * vec4{lhs.normal * lhs.distance, T(1)};
    const Vector<T, 4> n = rhs.Inverse().Transpose() * vec4{lhs.normal, T(0)};
    return Plane<T>{n.xyz, Dot(Vector<T, 3>{p.xyz}, Vector<T, 3>{n.xyz})};
}

template <typename T>
inline constexpr linalg::Vector<T, 3> GetPlaneIntersectionPoint(
    const linalg::Plane<T>& p0,
    const linalg::Plane<T>& p1,
    const linalg::Plane<T>& p2)
{
    const T d = linalg::Matrix<T, 3, 3>{p0.normal, p1.normal, p2.normal}.Determinant();
    if(AlmostEqual(d, T(0))) return Vector<T, 3>::Zero();
    const T d0 = p0.normal.Mag2() * p0.distance;
    const T d1 = p1.normal.Mag2() * p1.distance;
    const T d2 = p2.normal.Mag2() * p2.distance;
    const linalg::Vector<T, 3> c0 = Cross(p2.normal, p1.normal);
    const linalg::Vector<T, 3> c1 = Cross(p0.normal, p2.normal);
    const linalg::Vector<T, 3> c2 = Cross(p1.normal, p0.normal);
    return (d0 * c0 + d1 * c1 + d2 * c2) / d;
}