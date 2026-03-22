#ifndef LINALG_BOUNDING_BOX_HPP_
#define LINALG_BOUNDING_BOX_HPP_

#include "vector.hpp"
#include <array>
#include <vector>

namespace linalg
{
    /*forward declarations*/
    template <typename, len_t>
    class Transform;
    template <typename, len_t, len_t>
    class Matrix;
    
    template <typename, len_t>
    class BoundingBox {};
    
    template <typename T>
    class BoundingBox<T, 3>
    {
    public:
        Vector<T, 3> pos;
        Vector<T, 3> size;
        Vector<T, 3> rotation;
    public:
        inline constexpr BoundingBox& operator=(BoundingBox<T, 3>&& lhs) = default;
        inline constexpr BoundingBox& operator=(const BoundingBox<T, 3>& lhs) = default;
        inline constexpr BoundingBox(BoundingBox<T, 3>&& lhs) = default;
        inline constexpr BoundingBox(const BoundingBox<T, 3>& lhs) = default;
        constexpr BoundingBox(const Vector<T, 3>& pos = Vector<T, 3>::Zero(),
            const Vector<T, 3>& size = Vector<T, 3>::One(),
            const Vector<T, 3>& rotation = Vector<T, 3>::Zero());
    public:
        static constexpr BoundingBox<T, 3> FromTransform(const Transform<T, 3>& transform);
    public:
        constexpr bool Overlaps(const Vector<T, 3>& p) const;
        constexpr bool Overlaps(const BoundingBox<T, 3>& box) const;
        constexpr bool Overlaps(const Vector<T, 3>& pos0, const Vector<T, 3>& pos1, const Vector<T, 3>& pos2) const;
        constexpr std::array<Vector<T, 3>, 8> GetVertices() const;
        constexpr std::array<Vector<T, 3>, 3> GetAxes() const;
        constexpr Transform<T, 3> ToTransform() const;
    public:
        template <typename U>
        friend constexpr BoundingBox<T, 3>& operator*=(BoundingBox<T, 3>& lhs, const Matrix<T, 4, 4>& rhs);
        template <typename U>
        friend constexpr BoundingBox<T, 3> operator*(const BoundingBox<T, 3>& lhs, const Matrix<T, 4, 4>& rhs);
    };
    template <typename T>
    class BoundingBox<T, 2>
    {
    public:
        Vector<T, 2> pos;
        Vector<T, 2> size;
        T rotation;
    public:
        inline constexpr BoundingBox& operator=(BoundingBox<T, 2>&& lhs) = default;
        inline constexpr BoundingBox& operator=(const BoundingBox<T, 2>& lhs) = default;
        inline constexpr BoundingBox(BoundingBox<T, 2>&& lhs) = default;
        inline constexpr BoundingBox(const BoundingBox<T, 2>& lhs) = default;
        constexpr BoundingBox(const Vector<T, 2>& pos = Vector<T, 2>::Zero(),
            const Vector<T, 2>& size = Vector<T, 2>::One(),
            const T& rotation = T(0));
    public:
        static constexpr BoundingBox<T, 2> FromTransform(const Transform<T, 2>& transform);
    public:
        template <int32_t P = 3>
        constexpr bool Overlaps(const Vector<T, 2>& p) const;
        constexpr bool Overlaps(const BoundingBox<T, 2>& box) const;
        bool Overlaps(const Vector<T, 2>& pos0, const Vector<T, 2>& pos1, const Vector<T, 2>& pos2) const;
        template <size_t N>
        bool Overlaps(const std::array<Vector<T, 2>, N>& vertices) const;
        bool Overlaps(const std::vector<Vector<T, 2>>& vertices) const;
        constexpr std::array<Vector<T, 2>, 4> GetVertices() const;
        constexpr Transform<T, 2> ToTransform() const;
    public:
        template <typename U>
        friend constexpr BoundingBox<U, 2>& operator*=(BoundingBox<U, 2>& lhs, const Matrix<U, 3, 3>& rhs);
        template <typename U>
        friend constexpr BoundingBox<U, 2> operator*(const BoundingBox<U, 2>& lhs, const Matrix<U, 3, 3>& rhs);
    };
    
}; /*namespace linalg*/

#endif /*LINALG_BOUNDING_BOX_HPP_*/