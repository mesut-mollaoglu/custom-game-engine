#include "frustum.hpp"

template <typename T>
inline constexpr void Frustum<T>::SetMatrix(const Matrix<T, 4, 4>& lhs)
{
    left = Plane<T>{lhs.GetRow(3) + lhs.GetRow(0)}.Norm();
    right = Plane<T>{lhs.GetRow(3) - lhs.GetRow(0)}.Norm();
    bottom = Plane<T>{lhs.GetRow(3) + lhs.GetRow(1)}.Norm();
    top = Plane<T>{lhs.GetRow(3) - lhs.GetRow(1)}.Norm();
    near = Plane<T>{lhs.GetRow(3) + lhs.GetRow(2)}.Norm();
    far = Plane<T>{lhs.GetRow(3) - lhs.GetRow(2)}.Norm();
    this->m_mat = lhs;
}

template <typename T>
inline constexpr const Matrix<T, 4, 4>& Frustum<T>::GetMatrix() const
{
    return m_mat;
}

template <typename T>
inline constexpr bool Frustum<T>::Overlaps(const BoundingBox<T, 3>& box)
{
    //TODO
    return false;
}

template <typename T>
inline constexpr bool Frustum<T>::Overlaps(const BoundingSphere<T, 3>& sphere)
{
    return far.Intersects(sphere) != Intersection::Back &&
    near.Intersects(sphere) != Intersection::Back &&
    top.Intersects(sphere) != Intersection::Back &&
    bottom.Intersects(sphere) != Intersection::Back &&
    left.Intersects(sphere) != Intersection::Back &&
    right.Intersects(sphere) != Intersection::Back;
}

template <typename T>
inline constexpr bool Frustum<T>::Overlaps(const BoundingBox<T, 2>& box)
{
    //TODO
    return false;
}

template <typename T>
inline constexpr Intersection Frustum<T>::Intersects(const Plane<T>& plane)
{
    //TODO
    return Intersection::Intersects;
}

template <typename T>
inline constexpr bool Frustum<T>::Overlaps(const Vector<T, 3>& point)
{
    if(near.Distance(point) <= T(0))
        return false;
    if(far.Distance(point) <= T(0))
        return false;
    if(left.Distance(point) <= T(0))
        return false;
    if(right.Distance(point) <= T(0))
        return false;
    if(top.Distance(point) <= T(0))
        return false;
    if(bottom.Distance(point) <= T(0))
        return false;
    return true;
}

template <typename T>
inline constexpr const std::array<Vector<T, 3>, 8> Frustum<T>::GetCorners() const
{
    return
    {
        GetPlaneIntersectionPoint(far, right, top),
        GetPlaneIntersectionPoint(far, right, bottom),
        GetPlaneIntersectionPoint(far, left, bottom),
        GetPlaneIntersectionPoint(far, left, top),
        GetPlaneIntersectionPoint(near, left, top),
        GetPlaneIntersectionPoint(near, left, bottom),
        GetPlaneIntersectionPoint(near, right, bottom),
        GetPlaneIntersectionPoint(near, right, top)
    };
}