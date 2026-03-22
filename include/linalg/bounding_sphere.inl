#include "bounding_sphere.hpp"
#include "bounding_box.hpp"

template <typename T, len_t N>
inline constexpr linalg::BoundingSphere<T, N>::BoundingSphere(
    const Vector<T, N>& pos,
    const T& radius)
: pos(pos), radius(radius) {}

template <typename T, len_t N>
inline constexpr bool linalg::BoundingSphere<T, N>::Overlaps(const Vector<T, N>& p) const
{
    return (p - pos).Mag() <= radius;
}

template <typename T, len_t N>
inline bool linalg::BoundingSphere<T, N>::Overlaps(const BoundingBox<T, N>& box) const
{
    return GetClosestDistanceToPolygon(box.GetVertices(), pos) <= radius;
}

template <typename T, len_t N>
inline constexpr bool linalg::BoundingSphere<T, N>::Overlaps(const BoundingSphere<T, N>& sphere) const
{
    return (pos - sphere.pos).Mag() <= (radius + sphere.radius);
}

template <typename T, len_t N>
inline bool linalg::BoundingSphere<T, N>::Overlaps(const Vector<T, N>& pos0, const Vector<T, N>& pos1, const Vector<T, N>& pos2) const
{
    return this->Overlaps({pos0, pos1, pos2});
}

template <typename T, len_t N>
template <size_t S>
inline bool linalg::BoundingSphere<T, N>::Overlaps(const std::array<Vector<T, N>, S>& vertices) const
{
    return GetClosestDistanceToPolygon(vertices, pos) <= radius;
}

template <typename T, len_t N>
inline bool linalg::BoundingSphere<T, N>::Overlaps(const std::vector<Vector<T, N>>& vertices) const
{
    return GetClosestDistanceToPolygon(vertices, pos) <= radius;
}