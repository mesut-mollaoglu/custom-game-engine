#ifndef LINALG_FRUSTUM_HPP_
#define LINALG_FRUSTUM_HPP_

#include "config.hpp"

namespace linalg
{
    /*forward declarations*/
    template <typename, len_t, typename = void>
    class Vector;
    template <typename, len_t, len_t>
    class Matrix;
    enum Intersection : uint8_t;
    template <typename>
    class Plane;
    template <typename, len_t>
    class BoundingBox;
    template <typename, len_t>
    class BoundingSphere;
    /*frustum definition*/
    template <typename T>
    class Frustum
    {
    public:
        Plane<T> far, near, top, bottom, right, left;
    private:
        Matrix<T, 4, 4> m_mat = Matrix<T, 4, 4>::Identity();
    public:
        inline constexpr Frustum() = default;
        inline constexpr Frustum& operator=(Frustum&& frustum) = default;
        inline constexpr Frustum& operator=(const Frustum& frustum) = default;
        inline constexpr Frustum(const Frustum& frustum) = default;
        inline constexpr Frustum(Frustum&& frustum) = default;
    public:
        constexpr void SetMatrix(const Matrix<T, 4, 4>& lhs);
        constexpr const Matrix<T, 4, 4>& GetMatrix() const;
        constexpr bool Overlaps(const BoundingBox<T, 3>& box);
        constexpr bool Overlaps(const BoundingSphere<T, 3>& sphere);
        constexpr bool Overlaps(const BoundingBox<T, 2>& box);
        constexpr Intersection Intersects(const Plane<T>& plane);
        constexpr bool Overlaps(const Vector<T, 3>& point);
        constexpr const std::array<Vector<T, 3>, 8> GetCorners() const;
    };
    
}; /*namespace linalg*/

#include "frustum.inl"

#endif /*LINALG_FRUSTUM_HPP_*/