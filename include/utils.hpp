#ifndef UTILS_HPP
#define UTILS_HPP

#include <float.h>

#define STR_HELPER(L) #L
#define STR(L) STR_HELPER(L)
#define UNICODE_STR(L) L##STR_HELPER(L)

#define DEFINE_LOG_ENUM                               \
BEGIN_ENUM(Error)                                     \
{                                                     \
    DECLARE_ENUM_ELEMENT(Error, Fatal),               \
    DECLARE_ENUM_ELEMENT(Error, InvalidShader),       \
    DECLARE_ENUM_ELEMENT(Error, Unitialized),         \
    DECLARE_ENUM_ELEMENT(Error, UnableToCreateTexture)\
};                                                    \

#define DEFINE_WARNING_ENUM                    \
BEGIN_ENUM(Warning)                            \
{                                              \
    DECLARE_ENUM_ELEMENT(Warning, Placeholder) \
};                                             \

#define BEGIN_ENUM(ENUM_NAME) enum class ENUM_NAME : std::uint8_t
#define DECLARE_ENUM_ELEMENT(ENUM_NAME, ENUM_ELEMENT) ENUM_ELEMENT

class Logger
{
public:
    DEFINE_LOG_ENUM
    DEFINE_WARNING_ENUM
private:
    static inline constexpr std::string_view s_kDefaultErrorCode = "Error Code Not Found";
#undef BEGIN_ENUM
#undef DECLARE_ENUM_ELEMENT
#define DECLARE_ENUM_ELEMENT(ENUM_NAME, ENUM_ELEMENT) {ENUM_NAME::ENUM_ELEMENT, STR(ENUM_NAME::ENUM_ELEMENT)}
#define BEGIN_ENUM(ENUM_NAME) public: static inline const std::string_view& GetString(const ENUM_NAME& e)        \
{return s_kMap##ENUM_NAME##ElementNames.count(e) ? s_kMap##ENUM_NAME##ElementNames.at(e) : s_kDefaultErrorCode;} \
private: const static inline std::unordered_map<ENUM_NAME, std::string_view> s_kMap##ENUM_NAME##ElementNames =   
DEFINE_LOG_ENUM
DEFINE_WARNING_ENUM
};

#define LOG(CONDITION, ERROR, MESSAGE) if(!(CONDITION))   \
{std::cout << Logger::GetString(ERROR) << ": " << MESSAGE \
<< ", Line " << __LINE__ << ", File " << __FILE__ << ".\n";}

#define DEFINE_ENUM_OPERATORS(ENUM_NAME)                                                                 \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::underlying_type_t<ENUM_NAME>>          \
operator&(const ENUM_NAME& lhs, const std::underlying_type_t<ENUM_NAME>& rhs)                            \
{                                                                                                        \
    return static_cast<std::underlying_type_t<ENUM_NAME>>                                                \
        (static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) & rhs);                                     \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, ENUM_NAME>                                  \
operator|(const ENUM_NAME& lhs, const std::underlying_type_t<ENUM_NAME>& rhs)                            \
{                                                                                                        \
    return static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) | rhs);            \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::underlying_type_t<ENUM_NAME>>          \
operator&(const std::underlying_type_t<ENUM_NAME>& lhs, const ENUM_NAME& rhs)                            \
{                                                                                                        \
    return static_cast<std::underlying_type_t<ENUM_NAME>>                                                \
        (lhs & static_cast<std::underlying_type_t<ENUM_NAME>>(rhs));                                     \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, ENUM_NAME>                                  \
operator|(const std::underlying_type_t<ENUM_NAME>& lhs, const ENUM_NAME& rhs)                            \
{                                                                                                        \
    return static_cast<ENUM_NAME>(lhs | static_cast<std::underlying_type_t<ENUM_NAME>>(rhs));            \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::underlying_type_t<ENUM_NAME>>          \
operator&(const ENUM_NAME& lhs, const ENUM_NAME& rhs)                                                    \
{                                                                                                        \
    return static_cast<std::underlying_type_t<ENUM_NAME>>                                                \
        (static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) &                                           \
        static_cast<std::underlying_type_t<ENUM_NAME>>(rhs));                                            \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, ENUM_NAME>                                  \
operator|(const ENUM_NAME& lhs, const ENUM_NAME& rhs)                                                    \
{                                                                                                        \
    return static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) |                  \
        static_cast<std::underlying_type_t<ENUM_NAME>>(rhs));                                            \
}                                                                                                        \
template <typename T>                                                                                    \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME> && std::is_integral_v<T>, ENUM_NAME>         \
operator<<(const ENUM_NAME& lhs, const T& rhs)                                                           \
{                                                                                                        \
    return static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) << rhs);           \
}                                                                                                        \
template <typename T>                                                                                    \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME> && std::is_integral_v<T>, ENUM_NAME>         \
operator>>(const ENUM_NAME& lhs, const T& rhs)                                                           \
{                                                                                                        \
    return static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) >> rhs);           \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::add_lvalue_reference_t<ENUM_NAME>>     \
operator|=(ENUM_NAME& lhs, const std::underlying_type_t<ENUM_NAME>& rhs)                                 \
{                                                                                                        \
    return lhs = static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) | rhs);      \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::add_lvalue_reference_t<ENUM_NAME>>     \
operator&=(ENUM_NAME& lhs, const std::underlying_type_t<ENUM_NAME>& rhs)                                 \
{                                                                                                        \
    return lhs = static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) & rhs);      \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::add_lvalue_reference_t<ENUM_NAME>>     \
operator|=(ENUM_NAME& lhs, const ENUM_NAME& rhs)                                                         \
{                                                                                                        \
    return lhs = static_cast<ENUM_NAME>(                                                                 \
        static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) |                                            \
        static_cast<std::underlying_type_t<ENUM_NAME>>(rhs));                                            \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::add_lvalue_reference_t<ENUM_NAME>>     \
operator&=(ENUM_NAME& lhs, const ENUM_NAME& rhs)                                                         \
{                                                                                                        \
    return lhs = static_cast<ENUM_NAME>(                                                                 \
        static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) &                                            \
        static_cast<std::underlying_type_t<ENUM_NAME>>(rhs));                                            \
}                                                                                                        \
template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>                                \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::add_lvalue_reference_t<ENUM_NAME>>     \
operator<<=(ENUM_NAME& lhs, const T& rhs)                                                                \
{                                                                                                        \
    return lhs = static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) << rhs);     \
}                                                                                                        \
template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>                                \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, std::add_lvalue_reference_t<ENUM_NAME>>     \
operator>>=(ENUM_NAME& lhs, const T& rhs)                                                                \
{                                                                                                        \
    return lhs = static_cast<ENUM_NAME>(static_cast<std::underlying_type_t<ENUM_NAME>>(lhs) >> rhs);     \
}                                                                                                        \
inline constexpr std::enable_if_t<std::is_enum_v<ENUM_NAME>, ENUM_NAME> operator~(const ENUM_NAME& lhs)  \
{                                                                                                        \
    return static_cast<ENUM_NAME>(~static_cast<std::underlying_type_t<ENUM_NAME>>(lhs));                 \
}                                                                                                        \

template<typename... Ts>
struct overloads : Ts... { using Ts::operator()...; };

template <typename T>
struct type_identity
{
    using type = T;
};

template <typename T>
using type_identity_t = typename type_identity<T>::type;

template <typename T, typename = void>
struct inner_type
{
    using type = T;
};

template <typename T>
struct inner_type<T, std::void_t<typename T::value_type>>
{
    using type = typename T::value_type;
};

template <typename T>
using inner_type_t = typename inner_type<T>::type;

template <std::size_t I, typename T, typename... Ts>
struct type_from_index
{
    using type = typename type_from_index<I - 1, Ts...>::type;
};

template <typename T, typename... Ts>
struct type_from_index<0, T, Ts...>
{
    using type = T;
};

template <std::size_t I, typename T, typename... Ts>
using type_from_index_t = typename type_from_index<I, T, Ts...>::type;

template <auto Head, auto... Args>
struct sum
{
    static constexpr std::common_type_t<decltype(Head), decltype(Args)...> value =
        Head + sum<Args...>::value;
};

template <auto Head>
struct sum<Head>
{
    static constexpr auto value = Head;
};

template <auto Head, auto... Args>
inline constexpr std::common_type_t<decltype(Head), decltype(Args)...> sum_v = sum<Head, Args...>::value;

template <typename... Ts>
inline constexpr bool are_arithmetic_v = std::conjunction_v<std::is_arithmetic<Ts>...>;

template <typename T, typename... Ts>
inline constexpr bool are_same_v = std::conjunction_v<std::is_same<T, Ts>...>;

template <typename T, typename U>
struct are_templates_same : std::is_same<T, U> {};

template <template <typename...> typename T, typename... Ts, typename... Us>
struct are_templates_same<T<Ts...>, T<Us...>> : std::true_type {};

template <typename T, typename U>
inline constexpr bool are_templates_same_v = are_templates_same<T, U>::value;

template <typename, typename = void>
struct is_contiguous : std::false_type {};

template <typename T>
struct is_contiguous<T, std::void_t<decltype(std::declval<T>().data())>> : std::true_type {};

template <typename T>
inline constexpr bool is_contiguous_v = is_contiguous<T>::value;

template <typename, typename = void>
struct has_index_operator : std::false_type {};

template <typename T>
struct has_index_operator<T, std::void_t<typename T::size_type,
    decltype(std::declval<T>().operator[](typename T::size_type()))>> : std::true_type {};

template <template <typename...> typename ContT, typename KeyT, typename T>
struct has_index_operator<ContT<KeyT, T>, std::void_t<typename ContT<KeyT, T>::key_type,
    decltype(std::declval<ContT<KeyT, T>>().operator[](KeyT()))>> 
    : std::is_same<KeyT, typename ContT<KeyT, T>::key_type> {};

template <typename... Ts>
inline constexpr bool has_index_operator_v = std::conjunction_v<has_index_operator<Ts>...>;

template<typename T, typename = void>
struct is_container : std::false_type {};

template <typename T>
struct is_container<T, std::void_t<
    decltype(std::declval<T>().begin()),
    decltype(std::declval<T>().end()),
    typename T::const_iterator>> : std::true_type {};

template <typename... Ts>
inline constexpr bool is_container_v = std::conjunction_v<is_container<Ts>...>;

template <typename T>
inline void SafeDelete(T* x)
{
    if(x)
    {
        delete x;
        x = nullptr;
    }
}

template <typename T>
inline void SafeDeleteArray(T x[])
{
    if(x)
    {
        delete[] x;
        x = nullptr;
    }
}

template <typename T>
inline void SafeRelease(T* x, std::void_t<decltype(std::declval<T>().Release())>* = 0)
{
    if(x)
    {
        x->Release();
        x = nullptr;
    }
}

using std::chrono::steady_clock;
using time_point = std::chrono::time_point<steady_clock>;

class MapKey;

using TypeInfoRef = std::reference_wrapper<const std::type_info>;

namespace std
{
    template <>
    struct hash<MapKey>
    {
        size_t operator()(const MapKey& key) const;
    };
    template <>
    struct hash<TypeInfoRef>
    {
        size_t operator()(const TypeInfoRef& key) const;
    };
    template <>
    struct equal_to<TypeInfoRef>
    {
        bool operator()(const TypeInfoRef& lhs, const TypeInfoRef& rhs) const;
    };
};

class MapKey : public std::variant<std::size_t, std::string>
{
public:
    using std::variant<std::size_t, std::string>::variant;
    template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
    inline MapKey(const T& x) noexcept : std::variant<std::size_t, std::string>(static_cast<std::size_t>(x)) {}
    inline std::variant<std::size_t, std::string>* GetAddressOf() noexcept {return this;}
};

const inline std::unordered_map<TypeInfoRef, const char*> g_kMapTypeSpecifiers = 
{
    {typeid(char), "c"},
    {typeid(unsigned char), "c"},
    {typeid(float), "f"},
    {typeid(double), "lf"},
    {typeid(long double), "Lf"},
    {typeid(long), "ld"},
    {typeid(long long), "lld"},
    {typeid(unsigned long), "lu"},
    {typeid(unsigned long long), "llu"},
    {typeid(int), "d"},
    {typeid(unsigned), "u"},
    {typeid(short), "hd"},
    {typeid(unsigned short), "hu"},
    {typeid(const wchar_t*), "s"},
    {typeid(const char*), "s"}
};

template <typename T>
inline const char* GetTypeSpecifier()
{
    if(g_kMapTypeSpecifiers.count(typeid(T)))
        return g_kMapTypeSpecifiers.at(typeid(T));
    else
        return "n";
}

template <typename T>
inline int GetGLIndexType()
{
    if constexpr(std::is_same_v<T, char>)
        return GL_BYTE;
    else if constexpr(std::is_same_v<T, unsigned char>)
        return GL_UNSIGNED_BYTE;
    else if constexpr(std::is_same_v<T, short>)
        return GL_SHORT;
    else if constexpr(std::is_same_v<T, unsigned short>)
        return GL_UNSIGNED_SHORT;
    else if constexpr(std::is_same_v<T, int>)
        return GL_INT;
    else if constexpr(std::is_same_v<T, unsigned int>)
        return GL_UNSIGNED_INT;
    return 0;
}

template <typename T>
inline constexpr T ReverseBytes(const T& value)
{
    constexpr std::size_t s = sizeof(T);
    union {T d; alignas(alignof(T)) std::uint8_t b[s];} dst, src = {value};
    for(std::size_t i = 0; i < s; i++)
        dst.b[i] = src.b[s - i - 1];
    return dst.d;
}

template <>
inline constexpr std::uint32_t ReverseBytes(const std::uint32_t& x)
{
    std::uint32_t res = 0u;
    res |= ((x >> 0) & 0xFF) << 24;
    res |= ((x >> 8) & 0xFF) << 16;
    res |= ((x >> 16) & 0xFF) << 8;
    res |= ((x >> 24) & 0xFF) << 0;
    return res;
}

template <typename T>
inline std::string_view ConvertToStringView(const T& x, std::enable_if_t<std::is_arithmetic_v<T>>* = 0)
{
    std::int32_t n = std::floor(std::log10(x)) + 2 + (x >= T(0) ? 0 : 1);
    if constexpr(std::is_floating_point_v<T>)
        n += std::numeric_limits<T>::max_digits10();
    char res[n];
    if constexpr(std::is_same_v<T, long double>)
        snprintf(res, n, "%Lf", x);
    else if constexpr(std::is_integral_v<T>)
        snprintf(res, n, "%d", x);
    else
        snprintf(res, n, "%f", x);
    return res;
}

namespace Detail
{
    using std::swap;
    template <typename T>
    struct would_call_std_swap_impl
    {
        struct tag {};
        template <typename U>
        tag swap(U&, U&);
        template <typename U>
        static inline constexpr std::integral_constant<bool, std::is_same_v<
        decltype(swap(std::declval<U&>(), std::declval<U&>())), tag>> check(int);
        template <typename>
        static inline constexpr std::false_type check(...);
        using type = decltype(check<T>(0));
    };
    template <typename T>
    struct would_call_std_swap : would_call_std_swap_impl<T>::type {};
    template <typename T>
    struct can_call_swap_impl
    {
        template <typename U>
        static inline constexpr decltype(std::swap(
            std::declval<U&>(), std::declval<U&>()), std::true_type()) check(int);
        template <typename>
        static inline constexpr std::false_type check(...);
        using type = decltype(check<T>(0));
    };
    template <typename T>
    struct can_call_swap : can_call_swap_impl<T>::type {};
};

template<typename T>
struct is_swappable : std::integral_constant<bool,
    Detail::can_call_swap<T>::value &&
    (!Detail::would_call_std_swap<T>::value ||
    (std::is_move_assignable<T>::value &&
    std::is_move_constructible<T>::value))> {};

template<typename T, std::size_t N>
struct is_swappable<T[N]> : is_swappable<T> {};

template <typename T>
inline constexpr bool is_swappable_v = is_swappable<T>::value;

template <typename CharT>
inline std::basic_string<CharT> operator+(const std::basic_string<CharT>& lhs,
    const type_identity_t<std::basic_string_view<CharT>>& rhs)
{
    std::basic_string<CharT> res;
    res.reserve(lhs.size() + rhs.size());
    res.append(lhs);
    res.append(rhs);
    return res;
}

template <typename CharT>
inline std::basic_string<CharT> operator+(
    const type_identity_t<std::basic_string_view<CharT>>& lhs,
    const std::basic_string<CharT>& rhs)
{
    std::basic_string<CharT> res;
    res.reserve(lhs.size() + rhs.size());
    res.append(lhs);
    res.append(rhs);
    return res;
}

template <typename CharT>
inline std::basic_string<CharT>& operator+=(
    std::basic_string<CharT>& lhs,
    const type_identity_t<std::basic_string_view<CharT>>& rhs)
    {return lhs = lhs + rhs;}

#endif