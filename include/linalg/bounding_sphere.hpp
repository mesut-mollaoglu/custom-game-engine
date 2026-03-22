#ifndef LINALG_BOUNDING_SPHERE_HPP_
#define LINALG_BOUNDING_SPHERE_HPP_

#include "config.hpp"
#include <array>
#include <vector>

namespace linalg
{
    /*forward declarations*/
    template <typename, len_t, typename = void>
    class Vector;
    template <typename>
    class Transform;
    template <typename, len_t>
    class BoundingBox;
    /*bounding sphere definition*/
    template <typename T, len_t N> 
    class BoundingSphere
    {
        static_assert(N == 2 || N == 3);
    public:
        Vector<T, N> pos;
        T radius;
    public:
        inline constexpr BoundingSphere& operator=(BoundingSphere<T, N>&& lhs) = default;
        inline constexpr BoundingSphere& operator=(const BoundingSphere<T, N>& lhs) = default;
        inline constexpr BoundingSphere(BoundingSphere<T, N>&& lhs) = default;
        inline constexpr BoundingSphere(const BoundingSphere<T, N>& lhs) = default;
        constexpr BoundingSphere(const Vector<T, N>& pos = Vector<T, N>::Zero(),
            const T& radius = T(0));
    public:
        static constexpr BoundingSphere<T, N> FromTransform(const Transform<T, N>& transform);
    public:
        constexpr bool Overlaps(const Vector<T, N>& p) const;
        bool Overlaps(const BoundingBox<T, N>& box) const;
        constexpr bool Overlaps(const BoundingSphere<T, N>& sphere) const;
        bool Overlaps(const Vector<T, N>& pos0, const Vector<T, N>& pos1, const Vector<T, N>& pos2) const;
        template <size_t S>
        bool Overlaps(const std::array<Vector<T, N>, S>& vertices) const;
        bool Overlaps(const std::vector<Vector<T, N>>& vertices) const;
    };
}; /*namespace linalg*/

#include "bounding_sphere.inl"

#endif /*LINALG_BOUNDING_SPHERE_HPP_*/