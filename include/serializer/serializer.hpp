#ifndef SERIALIZER_HPP_
#define SERIAlIZER_HPP_

#include <type_traits>
#include <stdint.h>

template <typename T>
class Serializer
{
    static_assert(std::is_arithmetic_v<T>);
public:
    enum class Format : uint8_t
    {
        HEX,
        DECIMAL,
        BINARY,
        OCTAL
    };
public:
    static void Serialize(const T&, const Serializer::Format&);
    static void Deserialize(T&);
};

extern template void Serializer<int8_t>::Serialize(const int8_t&, const Serializer::Format&);
extern template void Serializer<int16_t>::Serialize(const int16_t&, const Serializer::Format&);
extern template void Serializer<int32_t>::Serialize(const int32_t&, const Serializer::Format&);
extern template void Serializer<int64_t>::Serialize(const int64_t&, const Serializer::Format&);
extern template void Serializer<uint8_t>::Serialize(const uint8_t&, const Serializer::Format&);
extern template void Serializer<uint16_t>::Serialize(const uint16_t&, const Serializer::Format&);
extern template void Serializer<uint32_t>::Serialize(const uint32_t&, const Serializer::Format&);
extern template void Serializer<uint64_t>::Serialize(const uint64_t&, const Serializer::Format&);
extern template void Serializer<float>::Serialize(const float&, const Serializer::Format&);
extern template void Serializer<double>::Serialize(const double&, const Serializer::Format&);
extern template void Serializer<long double>::Serialize(long double const&, const Serializer::Format&);

template <>
class Serializer<const char*>
{
public:
    static void Serialize(const char*);
    static void Deserialize(const char*);
};

#include "serializer.inl"

#endif /*SERIALIZER_HPP_*/