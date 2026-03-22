#include "transform.hpp"
#include "quaternion.hpp"
#include "matrix.hpp"
#include "utils.hpp"

template <typename T>
inline constexpr linalg::Transform<T, 2>::Transform() {this->Reset();}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Rotate(const T& ang)
{
    m_matTransform *= GetRotationMatrix<T>(ang);
    m_invert = true;
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Scale(const T& w, const T& h)
{
    m_matTransform *= GetScalingMatrix<T>(w, h);
    m_invert = true;
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Scale(const Vector<T, 2>& scale)
{
    Scale(scale.w, scale.h);
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Translate(const T& x, const T& y)
{
    m_matTransform *= GetTranslationMatrix<T>(x, y);
    m_invert = true;
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Translate(const Vector<T, 2>& offset)
{
    Translate(offset.x, offset.y);
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Shear(const T& x, const T& y)
{
    m_matTransform *= GetShearMatrix<T>(x, y);
    m_invert = true;
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Shear(const Vector<T, 2>& shear)
{
    Shear(shear.x, shear.y);
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Reflect(bool x, bool y)
{
    m_matTransform *= Matrix<T, 3, 3>{y ? T(-1) : T(1), 0, 0, 0, x ? T(-1) : T(1), 0, 0, 0, 0};
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Reflect(const bvec2& refl)
{
    Reflect(refl.x, refl.y);
}

template <typename T>
inline constexpr const linalg::Vector<T, 2> linalg::Transform<T, 2>::GetTranslation() const
{
    return GetTranslationFromMatrix(m_matTransform);
}

template <typename T>
inline constexpr const linalg::Vector<T, 2> linalg::Transform<T, 2>::GetScale() const
{
    return GetScaleFromMatrix(m_matTransform);
}

template <typename T>
inline constexpr const T linalg::Transform<T, 2>::GetRotation() const
{
    return GetRotationFromMatrix(m_matTransform);
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Transform<T, 2>::Forward(const Vector<T, 2>& p) const
{
    return Forward(p.x, p.y);
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Transform<T, 2>::Forward(const T& x, const T& y) const
{
    const Vector<T, 3> vec = m_matTransform * Vector<T, 3>{x, y, T(1)};
    return vec.xy / (vec.z == T(0) ? T(1) : vec.z);
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Transform<T, 2>::Backward(const Vector<T, 2>& p) const
{
    return Backward(p.x, p.y);
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Transform<T, 2>::Backward(const T& x, const T& y) const
{
    const Vector<T, 3> vec = m_matInverted * Vector<T, 3>{x, y, T(1)};
    return vec.xy / (vec.z == T(0) ? T(1) : vec.z);
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Reset()
{
    m_matTransform = m_matInverted = Matrix<T, 3, 3>::Identity();
    m_invert = false;
}

template <typename T>
inline constexpr void linalg::Transform<T, 2>::Invert()
{
    if(m_invert)
    {
        m_matInverted = m_matTransform.Inverse();
        m_invert = false;
    }
}

template <typename T>
inline constexpr linalg::Transform<T, 3>::Transform(
    const Vector<T, 3>& position,
    const Quaternion<T>& rotation,
    const Vector<T, 3>& scale)
: position(position), rotation(rotation), scale(scale) {}

template <typename T>
inline constexpr linalg::Matrix<T, 4, 4> linalg::Transform<T, 3>::GetWorldMatrix() const
{
    return GetTranslationMatrix<T>(position) * 
        rotation.ToMatrix() * 
        GetScalingMatrix<T>(scale);
}

template <typename T>
inline constexpr void linalg::Transform<T, 3>::Reset()
{
    scale = Vector<T, 3>::One();
    position = Vector<T, 3>::Zero();
    rotation = Quaternion<T>::Identity();
}

template <typename T>
inline constexpr linalg::Transform<T, 3> linalg::Transform<T, 3>::Lerp(
    const type_identity_t<Transform<T, 3>>& rhs,
    const double t) const
{
    return Transform<T, 3>
    {
        Lerp(this->position, rhs.position, t),
        Slerp(this->rotation, rhs.rotation, t),
        Lerp(this->scale, rhs.scale, t)
    };
}

template <typename T>
inline constexpr linalg::Transform<T, 3> Lerp(
    const linalg::Transform<T, 3>& lhs,
    const type_identity_t<linalg::Transform<T, 3>>& rhs,
    const double t)
{
    return lhs.Lerp(rhs, t);
}

template <typename T>
inline constexpr linalg::Vector<T, 3>& linalg::Transform<T, 3>::GetTranslation() const
{
    return position;
}

template <typename T>
inline constexpr linalg::Vector<T, 3>& linalg::Transform<T, 3>::GetScale() const
{
    return scale;
}

template <typename T>
inline constexpr linalg::Quaternion<T>& linalg::Transform<T, 3>::GetRotation() const
{
    return rotation;
}

template <typename T>
inline constexpr linalg::BoundingBox<T, 3> linalg::BoundingBox<T, 3>::FromTransform(const Transform<T, 3>& transform)
{
    return BoundingBox<T, 3>
    {
        transform.position,
        transform.scale,
        QuaternionToEulerAngles(transform.rotation)    
    };
}

template <typename T, len_t N>
inline constexpr BoundingSphere<T, N> BoundingSphere<T, N>::FromTransform(const Transform<T, N>& transform)
{
    return BoundingSphere<T, N>
    {
        transform.position,
        Max(transform.scale)
    };
}

template <typename T>
inline constexpr Transform<T, 3> BoundingBox<T, 3>::ToTransform() const
{
    return Transform<T, 3>
    {
        pos,
        GetQuaternionFromEulerAngles(rotation),
        size
    };
}

template <typename T>
inline constexpr Transform<T, 2> BoundingBox<T, 2>::ToTransform() const
{
    //TODO
    return Transform<T, 2>();
}

template <typename T>
inline constexpr BoundingBox<T, 2> BoundingBox<T, 2>::FromTransform(const Transform<T, 2>& transform)
{
    //TODO
    return BoundingBox<T, 2>();
}