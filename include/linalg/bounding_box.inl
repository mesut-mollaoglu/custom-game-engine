#include "bounding_box.hpp"
#include "quaternion.hpp"
#include "vector.hpp"
#include <vector>

template <typename T>
inline constexpr linalg::BoundingBox<T, 3>::BoundingBox(
    const Vector<T, 3> &pos,
    const Vector<T, 3> &size,
    const Vector<T, 3> &rotation)
    : pos(pos), size(size), rotation(rotation) {}

template <typename T>
inline constexpr bool linalg::BoundingBox<T, 3>::Overlaps(const Vector<T, 3> &p) const
{
    const Matrix<T, 4, 4> inv = (GetTranslationMatrix(pos) * GetRotationMatrixFromEulerAngles(rotation) * GetScalingMatrix(size)).Inverse();
    const Vector<T, 4> transformed = inv * Vector<T, 4>{p, T(1)};
    return AABBOverlap(Vector<T, 3>::Zero(), Vector<T, 3>::One(), transformed.xyz, Vector<T, 3>::Zero());
}

template <typename T>
inline constexpr bool linalg::BoundingBox<T, 3>::Overlaps(const BoundingBox<T, 3> &box) const
{
    if (NotRotated(rotation) && NotRotated(box.rotation))
        return AABBOverlap(pos, size, box.pos, box.size);
    std::array<Vector<T, 3>, 15> all_axes;
    const std::array<Vector<T, 3>, 3> axes0 = GetAxes();
    const std::array<Vector<T, 3>, 3> axes1 = box.GetAxes();
    all_axes[0] = axes0[0];
    all_axes[1] = axes0[1];
    all_axes[2] = axes0[2];
    all_axes[3] = axes1[0];
    all_axes[4] = axes1[1];
    all_axes[5] = axes1[2];
    all_axes[6] = Cross(axes0[0], axes1[0]);
    all_axes[7] = Cross(axes0[1], axes1[0]);
    all_axes[8] = Cross(axes0[2], axes1[0]);
    all_axes[9] = Cross(axes0[0], axes1[1]);
    all_axes[10] = Cross(axes0[1], axes1[1]);
    all_axes[11] = Cross(axes0[2], axes1[1]);
    all_axes[12] = Cross(axes0[0], axes1[2]);
    all_axes[13] = Cross(axes0[1], axes1[2]);
    all_axes[14] = Cross(axes0[2], axes1[2]);
    return SATOverlap(box.GetVertices(), GetVertices(), all_axes);
}

template <typename T>
inline constexpr bool linalg::BoundingBox<T, 3>::Overlaps(const Vector<T, 3> &pos0, const Vector<T, 3> &pos1, const Vector<T, 3> &pos2) const
{
    const Vector<T, 3> norm = GetSurfaceNormal(pos0, pos1, pos2);
    std::array<Vector<T, 3>, 4> all_axes = GetAxes();
    all_axes[0] = Cross(norm, all_axes[0]);
    all_axes[1] = Cross(norm, all_axes[1]);
    all_axes[2] = Cross(norm, all_axes[2]);
    all_axes[3] = norm;
    return SATOverlap(GetVertices(), std::array<Vector<T, 3>, 3>{pos0, pos1, pos2}, all_axes);
}

template <typename T>
inline constexpr std::array<linalg::Vector<T, 3>, 8> linalg::BoundingBox<T, 3>::GetVertices() const
{
    const Vector<T, 3> half = size / T(2);
    const Quaternion<T> quat = GetQuaternionFromEulerAngles(rotation);
    return {
        pos + quat.Rotate(Vector<T, 3>{-half.x, -half.y, -half.z}),
        pos + quat.Rotate(Vector<T, 3>{-half.x, -half.y, half.z}),
        pos + quat.Rotate(Vector<T, 3>{-half.x, half.y, half.z}),
        pos + quat.Rotate(Vector<T, 3>{-half.x, half.y, -half.z}),
        pos + quat.Rotate(Vector<T, 3>{half.x, -half.y, -half.z}),
        pos + quat.Rotate(Vector<T, 3>{half.x, half.y, -half.z}),
        pos + quat.Rotate(Vector<T, 3>{half.x, -half.y, half.z}),
        pos + quat.Rotate(Vector<T, 3>{half.x, half.y, half.z})};
}

template <typename T>
inline constexpr std::array<linalg::Vector<T, 3>, 3> linalg::BoundingBox<T, 3>::GetAxes() const
{
    const Quaternion<T> quat = GetQuaternionFromEulerAngles(rotation);
    return {
        quat.Rotate(Vector<T, 3>::Right()),
        quat.Rotate(Vector<T, 3>::Up()),
        quat.Rotate(Vector<T, 3>::Forward())};
}

template <typename T>
inline constexpr linalg::BoundingBox<T, 3> &operator*=(linalg::BoundingBox<T, 3> &lhs, const linalg::Matrix<T, 4, 4> &rhs)
{
    lhs.pos += GetTranslationFromMatrix(rhs);
    lhs.size *= GetScaleFromMatrix(rhs);
    lhs.rotation = QuaternionToEuler(GetQuaternionFromEulerAngles(lhs.rotation) * GetQuaternionFromMatrix(GetRotationFromMatrix(rhs)));
    return lhs;
}

template <typename T>
inline constexpr linalg::BoundingBox<T, 3> operator*(const linalg::BoundingBox<T, 3> &lhs, const linalg::Matrix<T, 4, 4> &rhs)
{
    BoundingBox<T, 3> res = lhs;
    res *= rhs;
    return res;
}

template <typename T>
inline constexpr linalg::BoundingBox<T, 2>::BoundingBox(
    const Vector<T, 2> &pos,
    const Vector<T, 2> &size,
    const T &rotation)
    : pos(pos), size(size), rotation(rotation) {}

template <typename T>
template <int32_t P>
inline constexpr bool linalg::BoundingBox<T, 2>::Overlaps(const Vector<T, 2> &p) const
{
    const std::array<Vector<T, 2>, 4> vertices = GetVertices();
    return (T)std::abs(size.Area() - (GetTriangleArea(vertices[0], p, vertices[1]) + GetTriangleArea(vertices[1], p, vertices[2]) +
                                      GetTriangleArea(vertices[2], p, vertices[3]) + GetTriangleArea(vertices[0], p, vertices[3]))) < epsilon<T, P>;
}

template <typename T>
inline constexpr bool linalg::BoundingBox<T, 2>::Overlaps(const BoundingBox<T, 2> &box) const
{
    if (NotRotated(rotation) && NotRotated(box.rotation))
        return AABBOverlap(pos, size, box.pos, box.size);
    return SATOverlap(box.GetVertices(), GetVertices());
}

template <typename T>
inline bool linalg::BoundingBox<T, 2>::Overlaps(const Vector<T, 2> &pos0, const Vector<T, 2> &pos1, const Vector<T, 2> &pos2) const
{
    return this->Overlaps({pos0, pos1, pos2});
}

template <typename T>
template <std::size_t N>
inline bool linalg::BoundingBox<T, 2>::Overlaps(const std::array<Vector<T, 2>, N> &vertices) const
{
    return SATOverlap(GetVertices(), vertices);
}

template <typename T>
inline bool linalg::BoundingBox<T, 2>::Overlaps(const std::vector<linalg::Vector<T, 2>> &vertices) const
{
    return SATOverlap(this->GetVertices(), vertices);
}

template <typename T>
inline constexpr std::array<linalg::Vector<T, 2>, 4> linalg::BoundingBox<T, 2>::GetVertices() const
{
    const Vector<T, 2> half = size / T(2);
    return {
        pos + Rotate<T>(rotation, -half),
        pos + Rotate<T>(rotation, {half.w, -half.h}),
        pos + Rotate<T>(rotation, half),
        pos + Rotate<T>(rotation, {-half.w, half.h})};
}

template <typename T>
inline constexpr linalg::BoundingBox<T, 2> &operator*=(linalg::BoundingBox<T, 2> &lhs, const linalg::Matrix<T, 3, 3> &rhs)
{
    lhs.pos += GetTranslationFromMatrix(rhs);
    lhs.size *= GetScaleFromMatrix(rhs);
    lhs.rotation += GetRotationFromMatrix(rhs);
    return lhs;
}

template <typename T>
inline constexpr linalg::BoundingBox<T, 2> operator*(const linalg::BoundingBox<T, 2> &lhs, const linalg::Matrix<T, 3, 3> &rhs)
{
    BoundingBox<T, 2> res = lhs;
    res *= rhs;
    return res;
}