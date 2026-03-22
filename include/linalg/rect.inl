#include "rect.hpp"

extern template class linalg::Rect<float>;
extern template class linalg::Rect<int32_t>;

template <typename T>
inline constexpr linalg::Rect<T>::Rect(const Vector<T, 2>& pos, const Vector<T, 2>& size)
: pos(pos), size(size) {}

template <typename T>
inline constexpr linalg::Rect<T>::Rect(const T& p, const T& s)
: pos(Vector<T, 2>{p}), size(Vector<T, 2>{s}) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Rect<T>::Rect(const Vector<A, 2>& pos, const Vector<B, 2>& size)
: pos(static_cast<Vector<T, 2>>(pos)), size(static_cast<Vector<T, 2>>(size)) {}

template <typename T>
template <typename A, typename B>
inline constexpr linalg::Rect<T>::Rect(const A& pos, const B& size)
: pos(Vector<T, 2>(static_cast<T>(pos))), size(Vector<T, 2>(static_cast<T>(size))) {}

template <typename T>
inline constexpr T linalg::Rect<T>::Left() const
{
    return pos.x;
}

template <typename T>
inline constexpr T linalg::Rect<T>::Top() const
{
    return pos.y;
}

template <typename T>
inline constexpr T linalg::Rect<T>::Right() const
{
    return pos.x + size.x;
}

template <typename T>
inline constexpr T linalg::Rect<T>::Bottom() const
{
    return pos.y + size.y;
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Rect<T>::TopRight() const
{
    return {Right(), Top()};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Rect<T>::BottomRight() const
{
    return {Right(), Bottom()};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Rect<T>::TopLeft() const
{
    return {Left(), Top()};
}

template <typename T>
inline constexpr linalg::Vector<T, 2> linalg::Rect<T>::BottomLeft() const
{
    return {Left(), Bottom()};
}

template <typename T>
inline constexpr linalg::Rect<T>& linalg::Rect<T>::Scale(const type_identity_t<linalg::Vector<T, 2>>& scale)
{
    size *= scale;
    return *this;
}

template <typename T>
inline constexpr linalg::Rect<T>& linalg::Rect<T>::Translate(const type_identity_t<linalg::Vector<T, 2>>& offset)
{
    pos += offset;
    return *this;
}

template <typename T>
inline constexpr linalg::Rect<T>& linalg::Rect<T>::Resize(const Vector<T, 2>& size)
{
    this->size = size;
    return *this;
}

template <typename T>
inline constexpr linalg::Rect<T>& linalg::Rect<T>::Relocate(const Vector<T, 2>& pos)
{
    this->pos = pos;
    return *this;
}

template <typename T>
template <typename U>
inline constexpr bool linalg::Rect<T>::Contains(const Vector<U, 2>& lhs) const
{
    return Contains(lhs.x, lhs.y);
}

template <typename T>
template <typename U>
inline constexpr bool linalg::Rect<T>::Contains(const U& x, const U& y) const
{
    return x >= pos.x && x <= pos.x + size.x && y <= pos.y + size.y && y >= pos.y;
}

template <typename T>
template <typename U>
inline constexpr bool linalg::Rect<T>::Contains(const Rect<U>& lhs) const
{
    return pos.x <= lhs.pos.x && pos.x + size.x >= lhs.pos.x + lhs.size.x && pos.y <= lhs.pos.y && pos.y + size.y >= lhs.pos.y + lhs.size.y;
}

template <typename T>
template <typename U>
inline constexpr bool linalg::Rect<T>::Overlaps(const Rect<U>& lhs) const
{
    return pos.x <= lhs.pos.x + lhs.size.x && lhs.pos.x <= pos.x + size.w && pos.y <= lhs.pos.y + lhs.size.y && lhs.pos.y <= pos.y + size.y;
}

template <typename T>
inline linalg::Vector<T, 2> linalg::Rect<T>::GetRandomPointInside() const
{
    return pos + Random::Next(Vector<T, 2>::Zero(), size);
}

template <typename T>
inline constexpr std::optional<linalg::Rect<T>> linalg::Rect<T>::GetOverlappingArea(const Rect<T>& lhs) const
{
    if(!Overlaps(lhs))
        return std::nullopt;
    else
        return Rect<T>{Max(pos, lhs.pos), Vector<T, 2>{pos.x > lhs.pos.x ? lhs.Right() - pos.x : Right() - lhs.pos.x, pos.y > lhs.pos.y ? lhs.Bottom() - pos.y : Bottom() - lhs.pos.y}};
}

template <typename T>
inline constexpr linalg::Rect<T> linalg::Rect<T>::Transform(const linalg::Transform<T, 2>& transform) const
{
    Vector<T, 2> start, end, p;
    p = start = transform.Forward(TopLeft());
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(BottomRight());
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(BottomLeft());
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(TopRight());
    start = Min(p, start); end = Max(p, end);
    if(end.x < start.x) std::swap(end.x, start.x);
    if(end.y < start.y) std::swap(end.y, start.y);
    return Rect<T>{start, end - start};
}

template <typename T, typename U>
inline constexpr bool operator==(const linalg::Rect<T>& lhs, const linalg::Rect<U>& rhs)
{
    return lhs.pos == rhs.pos && lhs.size == rhs.size;
}

template <typename T, typename U>
inline constexpr bool operator!=(const linalg::Rect<T>& lhs, const linalg::Rect<U>& rhs)
{
    return !(lhs == rhs);
}

template <typename T>
template <typename F> 
inline constexpr linalg::Rect<T>::operator linalg::Rect<F>() const
{
    return
    {
        static_cast<Vector<F, 2>>(pos),
        static_cast<Vector<F, 2>>(size)
    };
}