#ifndef LINALG_RECT_HPP_
#define LINALG_RECT_HPP_

#include "vector.hpp"
#include <optional>

namespace linalg
{
    template <typename, len_t>
    class Transform;
    
    template <typename T>
    class Rect
    {
    public:
        Vector<T, 2> pos;
        Vector<T, 2> size;
    public:
        constexpr Rect(const Vector<T, 2>& pos = Vector<T, 2>::Zero(),
            const Vector<T, 2>& size = Vector<T, 2>::Zero());
        constexpr Rect(const T& p, const T& s);
        template <typename A, typename B>
        constexpr Rect(const Vector<A, 2>& pos, const Vector<B, 2>& size);
        template <typename A, typename B>
        constexpr Rect(const A& pos, const B& size);
        inline constexpr Rect& operator=(const Rect& lhs) = default;
        inline constexpr Rect& operator=(Rect&& lhs) = default;
        inline constexpr Rect(const Rect& lhs) = default;
        inline constexpr Rect(Rect&& lhs) = default;
    public:
        constexpr T Left() const;
        constexpr T Top() const;
        constexpr T Right() const;
        constexpr T Bottom() const;
        constexpr Vector<T, 2> TopRight() const;
        constexpr Vector<T, 2> BottomRight() const;
        constexpr Vector<T, 2> TopLeft() const;
        constexpr Vector<T, 2> BottomLeft() const;
    public:
        constexpr Rect<T>& Scale(const type_identity_t<Vector<T, 2>>& scale);
        constexpr Rect<T>& Translate(const type_identity_t<Vector<T, 2>>& offset);
        constexpr Rect<T>& Resize(const Vector<T, 2>& size);
        constexpr Rect<T>& Relocate(const Vector<T, 2>& pos);
    public:
        template <typename U>
        constexpr bool Contains(const Vector<U, 2>& lhs) const;
        template <typename U>
        constexpr bool Contains(const U& x, const U& y) const;
        template <typename U>
        constexpr bool Contains(const Rect<U>& lhs) const;
        template <typename U>
        constexpr bool Overlaps(const Rect<U>& lhs) const;
    public:
        Vector<T, 2> GetRandomPointInside() const;
        constexpr std::optional<Rect<T>> GetOverlappingArea(const Rect<T>& lhs) const;
        constexpr Rect<T> Transform(const Transform<T, 2>& transform) const;
    public:
        template <typename Q, typename U>
        friend constexpr bool operator==(const Rect<Q>& lhs, const Rect<U>& rhs);
        template <typename Q, typename U>
        friend constexpr bool operator!=(const Rect<Q>& lhs, const Rect<U>& rhs);
        template <typename F> 
        constexpr operator Rect<F>() const;
    };
}; /*namespace linalg*/

#include "rect.inl"

#endif /*LINALG_RECT_HPP_*/