#ifndef LINALG_TRANSFORM_HPP_
#define LINALG_TRANSFORM_HPP_

#include "config.hpp"

namespace linalg
{
    /*forward declarations*/
    template <typename, len_t, typename = void>
    class Vector;
    template <typename>
    class Quaternion;
    template <typename, len_t, len_t>
    class Matrix;

    template <typename>
    struct type_identity_t;

    /*transform declaration*/
    template <typename T, len_t N>
    class Transform {};
    /*3d transform specialization*/
    template <typename T>
    class Transform<T, 2>
    {
    private:
        Matrix<T, 3, 3> m_matTransform;
        Matrix<T, 3, 3> m_matInverted;
        bool m_invert;
    public:
        inline constexpr Transform& operator=(const Transform& lhs) = default;
        inline constexpr Transform& operator=(Transform&& lhs) = default;
        inline constexpr Transform(const Transform& lhs) = default;
        inline constexpr Transform(Transform&& lhs) = default;
        constexpr Transform();
    public:
        constexpr void Rotate(const T& ang);
        constexpr void Scale(const T& w, const T& h);
        constexpr void Scale(const Vector<T, 2>& scale);
        constexpr void Translate(const T& x, const T& y);
        constexpr void Translate(const Vector<T, 2>& offset);
        constexpr void Shear(const T& x, const T& y);
        constexpr void Shear(const Vector<T, 2>& shear);
        constexpr void Reflect(bool x, bool y);
        constexpr void Reflect(const bvec2& refl);
        constexpr const Vector<T, 2> GetTranslation() const;
        constexpr const Vector<T, 2> GetScale() const;
        constexpr const T GetRotation() const;
        constexpr Vector<T, 2> Forward(const Vector<T, 2>& p) const;
        constexpr Vector<T, 2> Forward(const T& x, const T& y) const;
        constexpr Vector<T, 2> Backward(const Vector<T, 2>& p) const;
        constexpr Vector<T, 2> Backward(const T& x, const T& y) const;
        constexpr void Reset();
        constexpr void Invert();
    };
    /*2d transform specialization*/
    template <typename T>
    class Transform<T, 3>
    {
    public:
        Vector<T, 3> position;
        Quaternion<T> rotation;
        Vector<T, 3> scale;
    public:
        inline constexpr Transform& operator=(Transform&& lhs) = default;
        inline constexpr Transform& operator=(const Transform& lhs) = default;
        inline constexpr Transform(const Transform& lhs) = default;
        inline constexpr Transform(Transform&& lhs) = default;
        constexpr Transform(const Vector<T, 3>& position = Vector<T, 3>::Zero(),
            const Quaternion<T>& rotation = Quaternion<T>::Identity(),
            const Vector<T, 3>& scale = Vector<T, 3>::One());
        constexpr Vector<T, 3>& GetTranslation() const;
        constexpr Vector<T, 3>& GetScale() const;
        constexpr Quaternion<T>& GetRotation() const;
    public:
        constexpr Matrix<T, 4, 4> GetWorldMatrix() const;
        constexpr void Reset();
        constexpr Transform<T, 3> Lerp(const type_identity_t<Transform<T, 3>>& rhs, const double t) const;
    public:
        template <typename U>
        friend constexpr Transform<U, 3> Lerp(
            const Transform<U, 3>& lhs,
            const type_identity_t<Transform<U, 3>>& rhs,
            const double t);
    };
}; /*namespace linalg*/

#include "transform.inl"

#endif /*LINALG_TRANSFORM_HPP_*/