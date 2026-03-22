#include "serializer.hpp"

template <typename T>
inline void Serializer<T>::Serialize(const T& x, const Serializer::Format& fmt)
{
    (void)fmt;
    (void)x;
    return;
}

template <typename T>
inline void Serializer<T>::Deserialize([[maybe_unused]] T& x)
{
    return;
}