#ifndef MATH_HPP
#define MATH_HPP




#define ARITHMETIC_OPERATOR_TEST(T) true
#define LOGICAL_OPERATOR_TEST(T) std::is_same_v<T, bool>
#define BITWISE_OPERATOR_TEST(T) std::is_integral_v<T>
#define UNARY_OPERATOR_ARGS(TYPE) typename = std::enable_if_t<TYPE##_OPERATOR_TEST(T)>
#define BINARY_OPERATOR_ARGS(TYPE) typename = std::enable_if_t<TYPE##_OPERATOR_TEST(T) && TYPE##_OPERATOR_TEST(U)>

#define BINARY_OPERATOR_HELPER(OPERATION, TYPE, ARGS, SIZE)     \
len_t i = 0;                                                    \
TYPE<decltype(OPERATION), ARGS> res;                            \
for(; i < SIZE; i++)                                            \
    res[i] = OPERATION;                                         \
return res;                                                     \

#define ASSIGNMENT_OPERATOR_HELPER(OPERATION, SIZE)   \
for(len_t i = 0; i < SIZE; i++)                       \
    OPERATION;                                        \
return lhs;                                           \

#define COMPARISON_OPERATOR_HELPER_AND(CONDITION, SIZE)   \
for(len_t i = 0; i < SIZE; i++)                           \
    if(!(CONDITION))                                      \
        return false;                                     \
return true;                                              \

#define COMPARISON_OPERATOR_HELPER_OR(CONDITION, SIZE)   \
for(len_t i = 0; i < SIZE; i++)                          \
    if(CONDITION)                                        \
        return true;                                     \
return false;                                            \

#define FUNCTION_HELPER(OPERATION)  \
Vector<T, N> res;                   \
for(len_t i = 0; i < N; i++)        \
    res[i] = OPERATION;             \
return res;                         \

#define VECTOR_BINARY_OPERATOR_HELPER(OPERATION) BINARY_OPERATOR_HELPER(OPERATION, Vector, N, N)
#define SWIZZLE_BINARY_OPERATOR_HELPER(OPERATION) BINARY_OPERATOR_HELPER(OPERATION, Swizzle, Args..., S)

#define DEFINE_VECTOR_BINARY_OPERATOR(OPERATOR, TYPE)                                      \
template <typename T, typename U, len_t N, BINARY_OPERATOR_ARGS(TYPE)>                     \
inline constexpr auto operator OPERATOR(const Vector<T, N>& lhs, const U& rhs)             \
{                                                                                          \
    VECTOR_BINARY_OPERATOR_HELPER(lhs[i] OPERATOR rhs)                                     \
}                                                                                          \
template <typename T, typename U, len_t N, BINARY_OPERATOR_ARGS(TYPE)>                     \
inline constexpr auto operator OPERATOR(const T& lhs, const Vector<U, N>& rhs)             \
{                                                                                          \
    VECTOR_BINARY_OPERATOR_HELPER(lhs OPERATOR rhs[i])                                     \
}                                                                                          \
template <typename T, typename U, len_t N, BINARY_OPERATOR_ARGS(TYPE)>                     \
inline constexpr auto operator OPERATOR(const Vector<T, N>& lhs, const Vector<U, N>& rhs)  \
{                                                                                          \
    VECTOR_BINARY_OPERATOR_HELPER(lhs[i] OPERATOR rhs[i])                                  \
}                                                                                          \

#define DEFINE_SWIZZLE_BINARY_OPERATOR(OPERATOR, TYPE)                                                       \
template <typename U, len_t... Us, typename = typename                                                       \
std::enable_if_t<sizeof...(Us) == S && TYPE##_OPERATOR_TEST(T) && TYPE##_OPERATOR_TEST(U)>>                  \
inline friend constexpr auto operator OPERATOR(const Swizzle<T, Args...>& lhs, const Swizzle<U, Us...>& rhs) \
{                                                                                                            \
    SWIZZLE_BINARY_OPERATOR_HELPER(lhs[i] OPERATOR rhs[i])                                                   \
}                                                                                                            \
template <typename U, BINARY_OPERATOR_ARGS(TYPE)>                                                            \
inline friend constexpr auto operator OPERATOR(const Swizzle<T, Args...>& lhs, const Vector<U, S>& rhs)      \
{                                                                                                            \
    SWIZZLE_BINARY_OPERATOR_HELPER(lhs[i] OPERATOR rhs[i])                                                   \
}                                                                                                            \
template <typename U, BINARY_OPERATOR_ARGS(TYPE)>                                                            \
inline friend constexpr auto operator OPERATOR(const Vector<T, S>& lhs, const Swizzle<U, Args...>& rhs)      \
{                                                                                                            \
    SWIZZLE_BINARY_OPERATOR_HELPER(lhs[i] OPERATOR rhs[i])                                                   \
}                                                                                                            \
template <typename U, BINARY_OPERATOR_ARGS(TYPE)>                                                            \
inline friend constexpr auto operator OPERATOR(const Swizzle<T, Args...>& lhs, const U& rhs)                 \
{                                                                                                            \
    SWIZZLE_BINARY_OPERATOR_HELPER(lhs[i] OPERATOR rhs)                                                      \
}                                                                                                            \
template <typename U, BINARY_OPERATOR_ARGS(TYPE)>                                                            \
inline friend constexpr auto operator OPERATOR(const T& lhs, const Swizzle<U, Args...>& rhs)                 \
{                                                                                                            \
    SWIZZLE_BINARY_OPERATOR_HELPER(lhs OPERATOR rhs[i])                                                      \
}                                                                                                            \

#define DEFINE_VECTOR_UNARY_OPERATOR(OPERATOR, TYPE)                      \
template <typename T, len_t N, UNARY_OPERATOR_ARGS(TYPE)>                 \
inline constexpr Vector<T, N> operator OPERATOR(const Vector<T, N>& lhs)  \
{                                                                         \
    FUNCTION_HELPER(OPERATOR lhs[i])                                      \
}                                                                         \

#define DEFINE_SWIZZLE_UNARY_OPERATOR(OPERATOR, TYPE)                                         \
template <typename U = T, typename = std::enable_if_t<TYPE##_OPERATOR_TEST(U)>>               \
inline friend constexpr Swizzle<T, Args...> operator OPERATOR(const Swizzle<T, Args...>& lhs) \
{                                                                                             \
    Swizzle<T, Args...> res;                                                                  \
    for(len_t i = 0; i < S; i++)                                                              \
        res[i] = OPERATOR lhs[i];                                                             \
    return res;                                                                               \
}                                                                                             \

#define DEFINE_VECTOR_ASSIGNMENT_OPERATOR(OPERATOR, TYPE)                                               \
template <typename T, typename U, len_t N, BINARY_OPERATOR_ARGS(TYPE)>                                  \
inline constexpr decltype(auto) operator OPERATOR##=(Vector<T, N>& lhs, const Vector<U, N>& rhs)        \
{                                                                                                       \
    ASSIGNMENT_OPERATOR_HELPER(lhs[i] OPERATOR##= rhs[i], N)                                            \
}                                                                                                       \
template <typename T, typename U, len_t N, BINARY_OPERATOR_ARGS(TYPE)>                                  \
inline constexpr decltype(auto) operator OPERATOR##=(Vector<T, N>& lhs, const U& rhs)                   \
{                                                                                                       \
    ASSIGNMENT_OPERATOR_HELPER(lhs[i] OPERATOR##= rhs, N)                                               \
}                                                                                                       \
template <typename T, typename U, len_t N, len_t... Args, typename = typename                           \
std::enable_if_t<N == sizeof...(Args) && TYPE##_OPERATOR_TEST(T) && TYPE##_OPERATOR_TEST(U)>>           \
inline constexpr decltype(auto) operator OPERATOR##=(Vector<T, N>& lhs, const Swizzle<U, Args...>& rhs) \
{                                                                                                       \
    ASSIGNMENT_OPERATOR_HELPER(lhs[i] OPERATOR##= rhs[i], N)                                            \
}                                                                                                       \

#define DEFINE_SWIZZLE_ASSIGNMENT_OPERATOR(OPERATOR, TYPE)                                                         \
template <typename U, BINARY_OPERATOR_ARGS(TYPE)>                                                                  \
inline friend constexpr decltype(auto) operator OPERATOR##=(Swizzle<T, Args...>& lhs, const Vector<U, S>& rhs)     \
{                                                                                                                  \
    ASSIGNMENT_OPERATOR_HELPER(lhs[i] OPERATOR##= rhs[i], S)                                                       \
}                                                                                                                  \
template <typename U, BINARY_OPERATOR_ARGS(TYPE)>                                                                  \
inline friend constexpr decltype(auto) operator OPERATOR##=(Swizzle<T, Args...>& lhs, const U& rhs)                \
{                                                                                                                  \
    ASSIGNMENT_OPERATOR_HELPER(lhs[i] OPERATOR##= rhs, S)                                                          \
}                                                                                                                  \
template <typename U, len_t... Us, typename = typename                                                             \
std::enable_if_t<sizeof...(Us) == S && TYPE##_OPERATOR_TEST(T) && TYPE##_OPERATOR_TEST(U)>>                        \
inline friend constexpr decltype(auto) operator OPERATOR##=(Swizzle<T, Args...>& lhs, const Swizzle<U, Us...>& rhs)\
{                                                                                                                  \
    ASSIGNMENT_OPERATOR_HELPER(lhs[i] OPERATOR##= rhs[i], S)                                                       \
}                                                                                                                  \

#define DEFINE_VECTOR_COMPARISON_OPERATOR(OPERATOR, TYPE)                                  \
template <typename T, typename U, len_t N>                                                 \
inline constexpr bool operator OPERATOR(const Vector<T, N>& lhs, const Vector<U, N>& rhs)  \
{                                                                                          \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs[i], N)                           \
}                                                                                          \
template <typename T, typename U, len_t N>                                                 \
inline constexpr bool operator OPERATOR(const Vector<T, N>& lhs, const U& rhs)             \
{                                                                                          \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs, N)                              \
}                                                                                          \
template <typename T, typename U, len_t N>                                                 \
inline constexpr bool operator OPERATOR(const T& lhs, const Vector<U, N>& rhs)             \
{                                                                                          \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs OPERATOR rhs[i], N)                              \
}                                                                                          \

#define DEFINE_SWIZZLE_COMPARISON_OPERATOR(OPERATOR, TYPE)                                                  \
template <typename U, len_t... Us, typename = std::enable_if_t<sizeof...(Us) == S>>                         \
inline friend constexpr bool operator OPERATOR(const Swizzle<T, Args...>& lhs, const Swizzle<U, Us...>& rhs)\
{                                                                                                           \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs[i], S)                                            \
}                                                                                                           \
template <typename U>                                                                                       \
inline friend constexpr bool operator OPERATOR(const Swizzle<T, Args...>& lhs, const U& rhs)                \
{                                                                                                           \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs, S)                                               \
}                                                                                                           \
template <typename U>                                                                                       \
inline friend constexpr bool operator OPERATOR(const T& lhs, const Swizzle<U, Args...>& rhs)                \
{                                                                                                           \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs OPERATOR rhs[i], S)                                               \
}                                                                                                           \
template <typename U>                                                                                       \
inline friend constexpr bool operator OPERATOR(const Swizzle<T, Args...>& lhs, const Vector<U, S>& rhs)     \
{                                                                                                           \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs[i], S)                                            \
}                                                                                                           \
template <typename U>                                                                                       \
inline friend constexpr bool operator OPERATOR(const Vector<T, S>& lhs, const Swizzle<U, Args...>& rhs)     \
{                                                                                                           \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs[i], S)                                            \
}                                                                                                           \

#define DEFINE_UNARY_FUNCTION(FUNCTION)                               \
template <typename T, len_t N>                                        \
inline constexpr Vector<T, N> FUNCTION(const Vector<T, N>& lhs)       \
{                                                                     \
    FUNCTION_HELPER(FUNCTION(lhs[i]))                                 \
}                                                                     \
template <typename T, len_t... Args, len_t N = sizeof...(Args)>       \
inline constexpr Vector<T, N> FUNCTION(const Swizzle<T, Args...>& lhs)\
{                                                                     \
    FUNCTION_HELPER(FUNCTION(lhs[i]))                                 \
}                                                                     \

#define DEFINE_BINARY_FUNCTION(FUNCTION)                                                            \
template <typename T, len_t N>                                                                      \
inline constexpr Vector<T, N> FUNCTION(const Vector<T, N>& lhs, const Vector<T, N>& rhs)            \
{                                                                                                   \
    FUNCTION_HELPER(FUNCTION(lhs[i], rhs[i]))                                                       \
}                                                                                                   \
template <typename T, len_t N>                                                                      \
inline constexpr Vector<T, N> FUNCTION(const T& lhs, const Vector<T, N>& rhs)                       \
{                                                                                                   \
    FUNCTION_HELPER(FUNCTION(lhs, rhs[i]))                                                          \
}                                                                                                   \
template <typename T, len_t N>                                                                      \
inline constexpr Vector<T, N> FUNCTION(const Vector<T, N>& lhs, const T& rhs)                       \
{                                                                                                   \
    FUNCTION_HELPER(FUNCTION(lhs[i], rhs))                                                          \
}                                                                                                   \
template <typename T, len_t... Args, len_t N = sizeof...(Args)>                                     \
inline constexpr Vector<T, N> FUNCTION(const Swizzle<T, Args...>& lhs, const Vector<T, N>& rhs)     \
{                                                                                                   \
    FUNCTION_HELPER(FUNCTION(lhs[i], rhs[i]))                                                       \
}                                                                                                   \
template <typename T, len_t... Args, len_t N = sizeof...(Args)>                                     \
inline constexpr Vector<T, N> FUNCTION(const Vector<T, N>& lhs, const Swizzle<T, Args...>& rhs)     \
{                                                                                                   \
    FUNCTION_HELPER(FUNCTION(lhs[i], rhs[i]))                                                       \
}                                                                                                   \
template <typename T, len_t... Args, len_t... Ts, len_t N = sizeof...(Args),                        \
typename = std::enable_if_t<sizeof...(Ts) == sizeof...(Args)>>                                      \
inline constexpr Vector<T, N> FUNCTION(const Swizzle<T, Args...>& lhs, const Swizzle<T, Ts...>& rhs)\
{                                                                                                   \
    FUNCTION_HELPER(FUNCTION(lhs[i], rhs[i]))                                                       \
}                                                                                                   \

#define DEFINE_VECTOR_OPERATOR(OPERATOR, TYPE)    \
DEFINE_VECTOR_BINARY_OPERATOR(OPERATOR, TYPE)     \
DEFINE_VECTOR_ASSIGNMENT_OPERATOR(OPERATOR, TYPE) \

#define DEFINE_SWIZZLE_OPERATOR(OPERATOR, TYPE)    \
DEFINE_SWIZZLE_BINARY_OPERATOR(OPERATOR, TYPE)     \
DEFINE_SWIZZLE_ASSIGNMENT_OPERATOR(OPERATOR, TYPE) \

#define DEFINE_MATRIX_COMPARISON_OPERATOR(OPERATOR, TYPE)                                         \
template <typename T, typename U, len_t R, len_t C>                                               \
inline constexpr bool operator OPERATOR(const Matrix<T, R, C>& lhs, const Matrix<U, R, C>& rhs)   \
{                                                                                                 \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs[i], C)                                  \
}                                                                                                 \
template <typename T, typename U, len_t R, len_t C>                                               \
inline constexpr bool operator OPERATOR(const T& lhs, const Matrix<U, R, C>& rhs)                 \
{                                                                                                 \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs OPERATOR rhs[i], C)                                     \
}                                                                                                 \
template <typename T, typename U, len_t R, len_t C>                                               \
inline constexpr bool operator OPERATOR(const Matrix<T, R, C>& lhs, const U& rhs)                 \
{                                                                                                 \
    COMPARISON_OPERATOR_HELPER_##TYPE(lhs[i] OPERATOR rhs, C)                                     \
}                                                                                                 \




namespace Detail
{   
    template <typename T, typename U, typename = std::enable_if_t<are_arithmetic_v<T, U>>>
    inline constexpr decltype(auto) Min(const T& lhs, const U& rhs)
    {
        return lhs > rhs ? rhs : lhs;
    }
    template <typename T, typename U, typename = std::enable_if_t<are_arithmetic_v<T, U>>>
    inline constexpr decltype(auto) Max(const T& lhs, const U& rhs)
    {
        return lhs > rhs ? lhs : rhs;
    }
    template <typename X, typename Y, typename Z>
    inline constexpr decltype(auto) Min(const X& x, const Y& y, const Z& z)
    {
        return Min(x, Min(y, z));
    }
    template <typename X, typename Y, typename Z, typename W>
    inline constexpr decltype(auto) Min(const X& x, const Y& y, const Z& z, const W& w)
    {
        return Min(x, Min(y, z, w));
    }
    template <typename X, typename Y, typename Z>
    inline constexpr decltype(auto) Max(const X& x, const Y& y, const Z& z)
    {
        return Max(x, Max(y, z));
    }
    template <typename X, typename Y, typename Z, typename W>
    inline constexpr decltype(auto) Max(const X& x, const Y& y, const Z& z, const W& w)
    {
        return Max(x, Max(y, z, w));
    }
};

template <typename T, typename... Args, typename = std::enable_if_t<are_arithmetic_v<T, Args...>>>
inline constexpr decltype(auto) Max(const T& x, const Args&... args)
{
    constexpr std::size_t s = sizeof...(args);
    if constexpr(s == 0)
        return x;
    else if constexpr(s < 4)
        return Detail::Max<T, Args...>(x, args...);
    else
        return Max<Args...>(args...) > x ? Max<Args...>(args...) : x;
}

template <typename T, typename... Args, typename = std::enable_if_t<are_arithmetic_v<T, Args...>>>
inline constexpr decltype(auto) Min(const T& x, const Args&... args)
{
    constexpr std::size_t s = sizeof...(args);
    if constexpr(s == 0)
        return x;
    else if constexpr(s < 4)
        return Detail::Min<T, Args...>(x, args...);
    else
        return Min<Args...>(args...) < x ? Min<Args...>(args...) : x;
}

template <typename X, typename Y, typename Z>
inline constexpr decltype(auto) Clamp(const X& x, const Y& lo, const Z& hi)
{
    return Min(hi, Max(x, lo));
}

inline constexpr std::uint32_t HashCombine(std::uint32_t lhs, std::uint32_t rhs)
{
    lhs ^= rhs + 0x9e3779b9 + (lhs << 6) + (lhs >> 2);
    return lhs;
}



DEFINE_VECTOR_COMPARISON_OPERATOR(<=, AND)
DEFINE_VECTOR_COMPARISON_OPERATOR(>=, AND)
DEFINE_VECTOR_COMPARISON_OPERATOR(==, AND)
DEFINE_VECTOR_COMPARISON_OPERATOR(<, AND)
DEFINE_VECTOR_COMPARISON_OPERATOR(>, AND)
DEFINE_VECTOR_COMPARISON_OPERATOR(!=, OR)
DEFINE_VECTOR_BINARY_OPERATOR(&&, LOGICAL)
DEFINE_VECTOR_BINARY_OPERATOR(||, LOGICAL)
DEFINE_VECTOR_UNARY_OPERATOR(~, BITWISE)
DEFINE_VECTOR_UNARY_OPERATOR(!, LOGICAL)
DEFINE_VECTOR_UNARY_OPERATOR(-, ARITHMETIC)
DEFINE_VECTOR_OPERATOR(*, ARITHMETIC)
DEFINE_VECTOR_OPERATOR(/, ARITHMETIC)
DEFINE_VECTOR_OPERATOR(+, ARITHMETIC)
DEFINE_VECTOR_OPERATOR(-, ARITHMETIC)
DEFINE_VECTOR_OPERATOR(%, BITWISE)
DEFINE_VECTOR_OPERATOR(<<, BITWISE)
DEFINE_VECTOR_OPERATOR(>>, BITWISE)
DEFINE_VECTOR_OPERATOR(^, BITWISE)
DEFINE_VECTOR_OPERATOR(|, BITWISE)
DEFINE_VECTOR_OPERATOR(&, BITWISE)
DEFINE_UNARY_FUNCTION(abs)
DEFINE_UNARY_FUNCTION(floor)
DEFINE_UNARY_FUNCTION(round)
DEFINE_UNARY_FUNCTION(ceil)
DEFINE_UNARY_FUNCTION(Invert)
DEFINE_UNARY_FUNCTION(Fade)
DEFINE_UNARY_FUNCTION(Fract)
DEFINE_UNARY_FUNCTION(exp)
DEFINE_UNARY_FUNCTION(log2)
DEFINE_UNARY_FUNCTION(log10)
DEFINE_BINARY_FUNCTION(log)
DEFINE_BINARY_FUNCTION(Min)
DEFINE_BINARY_FUNCTION(Max)
DEFINE_BINARY_FUNCTION(Mod)
DEFINE_BINARY_FUNCTION(RotateLeft)
DEFINE_BINARY_FUNCTION(RotateRight)

namespace Random
{
    DEFINE_BINARY_FUNCTION(Next)
};

template <typename T, typename U, len_t TN, len_t UN>
struct are_templates_same<Vector<T, TN>, Vector<U, UN>> : std::true_type {};

template <typename T, len_t... Ts, typename U, len_t... Us>
struct are_templates_same<Swizzle<T, Ts...>, Swizzle<U, Us...>> : std::true_type {};

template <typename T, len_t N>
struct has_index_operator<Vector<T, N>, void> : std::true_type {};

template <typename T, len_t... Args>
struct has_index_operator<Swizzle<T, Args...>, void> : std::true_type {};

template <typename T, len_t N>
struct inner_type<Vector<T, N>, void>
{
    using type = T;
};

template <typename T, len_t... Args>
struct inner_type<Swizzle<T, Args...>, void>
{
    using type = T;
};

template <typename T, len_t N>
inline constexpr Vector<T, N>& operator++(Vector<T, N>& lhs)
{
    for(len_t i = 0; i < N; i++)
        ++lhs[i];
    return lhs;
}

template <typename T, len_t N>
inline constexpr Vector<T, N>& operator--(Vector<T, N>& lhs)
{
    for(len_t i = 0; i < N; i++)
        --lhs[i];
    return lhs;
}

template <typename T, len_t N>
inline constexpr Vector<T, N> operator++(Vector<T, N>& lhs, int)
{
    const Vector<T, N> res = lhs;
    ++lhs;
    return res;
}

template <typename T, len_t N>
inline constexpr Vector<T, N> operator--(Vector<T, N>& lhs, int)
{
    const Vector<T, N> res = lhs;
    --lhs;
    return res;
}

template <typename T, len_t N>
inline constexpr Vector<T, N> operator+(const Vector<T, N>& lhs)
{
    return lhs;
}

template <typename T, len_t N> 
inline std::ostream& operator<<(std::ostream& os, const Vector<T, N>& vec)
{
    os << '{';
    for(len_t i = 0; i < N; i++)
        os << vec[i] << (i != N - 1 ? ',' : '}');
    return os;
}

template <typename T, len_t N>
inline std::istream& operator>>(std::istream& is, Vector<T, N>& vec)
{
    len_t count = 0;
    char c;
    T value = T(0);
    while(count <= N)
    {
        is >> c;
        if(c == '{' || c == ',')
        {
            is >> value;
            vec[count] = value;
            ++count;
        }
        else if(c == '}')
            break;
    }
    if(count != N)
        throw std::runtime_error("Vector size is wrong!");
    return is;
}

template <typename T, typename U, len_t N>
inline constexpr bool AlmostEqual(const Vector<T, N>& lhs, const Vector<U, N>& rhs)
{
    for(len_t i = 0; i < N; i++)
        if(!AlmostEqual(lhs[i], rhs[i]))
            return false;
    return true;
}

template <typename T, typename U, len_t N> 
inline constexpr auto Dot(const Vector<T, N>& lhs, const Vector<U, N>& rhs)
{
    decltype(lhs[0] * rhs[0]) res = 0;
    for(len_t i = 0; i < N; i++)
        res += lhs[i] * rhs[i];
    return res;
}

template <typename T, typename U> 
inline constexpr auto Cross(const Vector<T, 3>& lhs, const Vector<U, 3>& rhs)
{
    return Vector<std::common_type_t<T, U>, 3>
    {
        lhs.y * rhs.z - lhs.z * rhs.y,
        lhs.z * rhs.x - lhs.x * rhs.z,
        lhs.x * rhs.y - lhs.y * rhs.x
    };
}

template <typename T, len_t N>
inline constexpr Vector<T, N> Smoothstep(const Vector<T, N>& lhs, const Vector<T, N>& rhs, const Vector<T, N>& x)
{
    Vector<T, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = Smoothstep(lhs[i], rhs[i], x[i]);
    return res;
}

template <typename T, len_t N>
inline constexpr Vector<T, N> Lerp(
    const type_identity_t<Vector<T, N>>& lhs,
    const type_identity_t<Vector<T, N>>& rhs,
    const double t)
{
    return (rhs - lhs) * t + lhs;
}

template <typename T, len_t N>
inline constexpr Vector<T, N> Slerp(
    const type_identity_t<Vector<T, N>>& lhs,
    const type_identity_t<Vector<T, N>>& rhs,
    const double t)
{
    const T d = std::clamp(Dot(lhs, rhs), T(-1), T(1));
    const double theta = std::acos(d) * t;
    const Vector<T, N> v = (rhs - lhs * d).Norm();
    return lhs * std::cos(theta) + v * std::sin(theta);
}

template <typename T, len_t N>
inline constexpr Vector<T, N> Reflect(const Vector<T, N>& vec, const Vector<T, N>& norm)
{
    return vec - T(2) * Dot(vec, norm) * norm;
}

template <typename T, len_t N>
inline constexpr Vector<T, N> Clamp(
    const Vector<T, N>& lhs,
    const type_identity_t<Vector<T, N>>& lo,
    const type_identity_t<Vector<T, N>>& hi)
{
    Vector<T, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = std::clamp(lhs[i], lo[i], hi[i]);
    return res;
}

template <typename T, len_t N>
inline constexpr Vector<T, N> Clamp(const Vector<T, N>& lhs, const T& lo, const T& hi)
{
    Vector<T, N> res;
    for(len_t i = 0; i < N; i++)
        res[i] = std::clamp(lhs[i], lo, hi);
    return res;
}

template <typename T, len_t N> 
inline constexpr T Min(const Vector<T, N>& lhs)
{
    T res = lhs[0];
    for(len_t i = 1; i < N; i++)
        res = std::min(lhs[i], res);
    return res;
}

template <typename T, len_t N> 
inline constexpr T Max(const Vector<T, N>& lhs)
{
    T res = lhs[0];
    for(len_t i = 1; i < N; i++)
        res = std::max(lhs[i], res);
    return res;
}

template <typename T>
inline constexpr T hypot(const Vector<T, 2>& lhs)
{
    return lhs.Mag();
}

template <typename T>
inline constexpr Vector<T, 3> RGB2HSV(const Vector<T, 3>& rgb)
{
    Vector<T, 3> res;
    const T cmax = Max(rgb);
    const T cmin = Min(rgb);
    if(cmax == cmin)
        return {T(0), T(0), cmax * T(100)};
    const T delta = cmax - cmin;
    if(cmax == rgb.r)
        res.h = Mod((rgb.g - rgb.b) / delta, T(6));
    else if(cmax == rgb.g)
        res.h = (rgb.b - rgb.r) / delta + T(2);
    else
        res.h = (rgb.r - rgb.g) / delta + T(4);
    res.h *= T(60);
    res.s = (delta / cmax) * T(100);
    res.v = cmax * T(100);
    return res;
}





template <typename T, typename U, len_t TR, len_t TC, len_t UR, len_t UC>
struct are_templates_same<Matrix<T, TR, TC>, Matrix<U, UR, UC>> : std::true_type {};

template <typename T, len_t R, len_t C>
struct has_index_operator<Matrix<T, R, C>, void> : std::true_type {};

template <typename T, len_t R, len_t C>
struct inner_type<Matrix<T, R, C>, void>
{
    using type = T;
};

DEFINE_MATRIX_COMPARISON_OPERATOR(<=, AND)
DEFINE_MATRIX_COMPARISON_OPERATOR(>=, AND)
DEFINE_MATRIX_COMPARISON_OPERATOR(==, AND)
DEFINE_MATRIX_COMPARISON_OPERATOR(<, AND)
DEFINE_MATRIX_COMPARISON_OPERATOR(>, AND)
DEFINE_MATRIX_COMPARISON_OPERATOR(!=, OR)

template <typename T>
inline constexpr Matrix<T, 4, 4> GetTranslationMatrix(const T& x, const T& y, const T& z)
{
    return Matrix<T, 4, 4>
    {
        T(1), T(0), T(0), x,
        T(0), T(1), T(0), y,
        T(0), T(0), T(1), z,
        T(0), T(0), T(0), T(1)
    };
}

template <typename T>
inline constexpr Matrix<T, 4, 4> GetTranslationMatrix(const Vector<T, 3>& lhs)
{
    return GetTranslationMatrix(lhs.x, lhs.y, lhs.z);
}

template <typename T>
inline constexpr Matrix<T, 4, 4> GetScalingMatrix(const T& x, const T& y, const T& z)
{
    return Matrix<T, 4, 4>
    {
        x, T(0), T(0), T(0),
        T(0), y, T(0), T(0),
        T(0), T(0), z, T(0),
        T(0), T(0), T(0), T(1)
    };
}

template <typename T>
inline constexpr Matrix<T, 4, 4> GetScalingMatrix(const Vector<T, 3>& lhs)
{
    return GetScalingMatrix(lhs.x, lhs.y, lhs.z);
}

template <typename T>
inline constexpr Matrix<T, 3, 3> GetRotationMatrix(const T& theta)
{
    return Matrix<T, 3, 3>{Matrix<T, 4, 4>::RotationZ(theta)};
}

template <typename T>
inline constexpr Matrix<T, 3, 3> GetTranslationMatrix(const T& x, const T& y)
{
    return Matrix<T, 3, 3>
    {
        T(1), T(0), x,
        T(0), T(1), y,
        T(0), T(0), T(1)
    };
}

template <typename T>
inline constexpr Matrix<T, 3, 3> GetTranslationMatrix(const Vector<T, 2>& lhs)
{
    return GetTranslationMatrix(lhs.x, lhs.y);
}

template <typename T>
inline constexpr Matrix<T, 3, 3> GetScalingMatrix(const T& x, const T& y)
{
    return Matrix<T, 3, 3>
    {
        x, T(0), T(0),
        T(0), y, T(0),
        T(0), T(0), T(1)
    };
}

template <typename T>
inline constexpr Matrix<T, 3, 3> GetScalingMatrix(const Vector<T, 2>& lhs)
{
    return GetScalingMatrix(lhs.x, lhs.y);
}

template <typename T>
inline constexpr Matrix<T, 3, 3> GetShearMatrix(const T& x, const T& y)
{
    return Matrix<T, 3, 3>
    {
        T(1), x, T(0),
        y, T(1), T(0),
        T(0), T(0), T(1)
    };
}

template <typename T>
inline constexpr Matrix<T, 3, 3> GetShearMatrix(const Vector<T, 2>& lhs)
{
    return GetShearMatrix(lhs.x, lhs.y);
}

template <typename T>
inline constexpr Vector<T, 3> GetTranslationFromMatrix(const Matrix<T, 4, 4>& lhs)
{
    return {lhs[3][0], lhs[3][1], lhs[3][2]};
}

template <typename T>
inline constexpr Vector<T, 3> GetScaleFromMatrix(const Matrix<T, 4, 4>& lhs)
{
    return 
    {
        Vector<T, 3>{lhs[0].xyz}.Mag(),
        Vector<T, 3>{lhs[1].xyz}.Mag(),
        Vector<T, 3>{lhs[2].xyz}.Mag()
    };
}

template <typename T>
inline constexpr Matrix<T, 4, 4> GetRotationFromMatrix(const Matrix<T, 4, 4>& lhs)
{
    const Vector<T, 3> scale = GetScaleFromMatrix(lhs);
    return Matrix<T, 4, 4>
    {
        Vector<T, 4>{lhs[0][0], lhs[1][0], lhs[2][0], T(0)} / scale.x,
        Vector<T, 4>{lhs[0][1], lhs[1][1], lhs[2][1], T(0)} / scale.y,
        Vector<T, 4>{lhs[0][2], lhs[1][2], lhs[2][2], T(0)} / scale.z,
        Vector<T, 4>{T(0), T(0), T(0), T(1)}
    };
}

template <typename T>
inline constexpr Vector<T, 2> GetTranslationFromMatrix(const Matrix<T, 3, 3>& lhs)
{
    return {lhs[2][0], lhs[2][1]};
}

template <typename T>
inline constexpr Vector<T, 2> GetScaleFromMatrix(const Matrix<T, 3, 3>& lhs)
{
    return 
    {
        Vector<T, 2>{lhs[0].xy}.Mag(),
        Vector<T, 2>{lhs[1].xy}.Mag()
    };
}

template <typename T>
inline constexpr T GetRotationFromMatrix(const Matrix<T, 3, 3>& lhs)
{
    return std::atan2(lhs[0][1], lhs[0][0]);
}

template <typename T>
inline constexpr Vector<T, 3> GetEulerAnglesFromMatrix(const Matrix<T, 4, 4>& lhs)
{
    if(std::abs(lhs[0][2]) != T(1))
    {
        const T pitch = -std::asin(lhs[0][2]);
        const T c = std::cos(pitch);
        return 
        {
            std::atan2(lhs[1][2] / c, lhs[2][2] / c),
            pitch,
            std::atan2(lhs[0][1] / c, lhs[0][0] / c)
        };
    }
    if(lhs[0][2] == T(-1))
        return 
        {
            std::atan2(lhs[1][0], lhs[2][0]),
            halfPi<T>,
            T(0)
        };
    else
        return 
        {
            std::atan2(-lhs[1][0], -lhs[2][0]),
            -halfPi<T>,
            T(0)
        };
}

template <typename T>
inline constexpr Vector<T, 3> GetEulerAnglesFromAxis(const T& theta, const Vector<T, 3>& axis)
{
    const Vector<T, 3> norm = axis.Norm();
    const T s = std::sin(theta);
    const T h = std::sin(theta / T(2));
    const T v = T(2) * h * h;
    return
    {
        std::atan2
        (
            norm.x * s + norm.y * norm.z * v, 
            T(1) - (norm.x * norm.x + norm.y * norm.y) * v
        ),
        T(2) * std::atan2
        (
            std::sqrt(T(1) + norm.y * s - v * norm.x * norm.z),
            std::sqrt(T(1) - norm.y * s + v * norm.x * norm.z)
        ) - halfPi<T>,
        std::atan2
        (
            norm.z * s + v * norm.x * norm.y,
            T(1) - v * (norm.y * norm.y + norm.z * norm.z)
        )
    };
}





template <typename T, typename U>
struct are_templates_same<Quaternion<T>, Quaternion<U>> : std::true_type {};

template <typename T>
struct has_index_operator<Quaternion<T>, void> : std::true_type {};

template <typename T>
struct inner_type<Quaternion<T>, void>
{
    using type = T;
};


template <typename T, len_t N> 
inline constexpr Vector<T, N> GetClosestPointOnLine(const Vector<T, N>& start, const Vector<T, N>& end, const Vector<T, N>& p)
{
    const Vector<T, N> d = end - start;
    const T val = Dot(p - start, d) / Dot(d, d);
    return start + std::clamp(val, T(0), T(1)) * d;
}

template <typename T>
inline constexpr T GetTriangleArea(const Vector<T, 2>& pos0, const Vector<T, 2>& pos1, const Vector<T, 2>& pos2)
{
    return std::abs(
        pos0.x * (pos1.y - pos2.y) +
        pos1.x * (pos2.y - pos0.y) +
        pos2.x * (pos0.y - pos1.y)
    ) / T(2);
}

template <typename T>
inline constexpr T GetTriangleArea(const Vector<T, 3>& pos0, const Vector<T, 3>& pos1, const Vector<T, 3>& pos2)
{
    const Vector<T, 3> side0 = (pos1 - pos0);
    const Vector<T, 3> side1 = (pos2 - pos0);
    const double theta = std::acos(Dot(side0, side1) / (side0.Mag() * side1.Mag()));
    return std::sin(theta) * side0.Mag() * side1.Mag() / T(2);
}

template <typename T>
inline constexpr bool GetPointInTriangle(const Vector<T, 2>& pos0, const Vector<T, 2>& pos1, const Vector<T, 2>& pos2, const Vector<T, 2>& p)
{
    return (T)std::abs(GetTriangleArea(pos0, pos1, pos2) - (GetTriangleArea(pos0, pos1, p) + 
        GetTriangleArea(pos0, pos2, p) + GetTriangleArea(pos1, pos2, p))) < epsilon<T>;
}

template <typename ContT, typename T>
inline std::enable_if_t<is_container_v<ContT> && std::is_same_v<inner_type_t<ContT>, Vector<T, 2>>, bool>
GetPointInPolygon(const ContT& poly, const Vector<T, 2>& vec, std::enable_if_t<has_index_operator_v<ContT>>* = 0)
{
    for(std::size_t i = 1; i < poly.size(); i++)
        if(GetPointInTriangle(poly[0], poly[i], poly[(i + 1) % poly.size()], vec))
            return true;
    return false;
}

template <typename T>
inline constexpr Vector<T, 2> Project(const Vector<T, 2>& vec, const Vector<T, 2>& norm)
{
    return norm * Dot(vec, norm) / norm.Mag2();
}

template <typename T>
inline constexpr Vector<T, 3> Project(const Vector<T, 3>& vec, const Vector<T, 3>& norm)
{
    const T mag = norm.Mag2();
    const T d = Dot(vec, norm);
    if(mag < epsilon<T>) return T(0);
    return norm * d / mag;
}

template <typename T>
inline constexpr Vector<T, 3> ProjectOntoPlane(const Vector<T, 3>& vec, const Vector<T, 3>& norm)
{
    const T mag = norm.Mag2();
    const T d = Dot(vec, norm);
    if(mag < epsilon<T>) return vec;
    return vec - norm * d / mag;
}

template <typename T, len_t N>
inline constexpr bool AABBOverlap(const Vector<T, N>& pos0, const Vector<T, N>& size0, const Vector<T, N>& pos1, const Vector<T, N>& size1)
{
    for(len_t i = 0; i < N; i++)
        if(pos0[i] - size0[i] / T(2) > pos1[i] + size1[i] / T(2) || pos0[i] + size0[i] / T(2) < pos1[i] - size1[i] / T(2))
            return false;
    return true;
}

template <typename ContTL, typename ContTR, typename T, len_t N>
inline bool SATCheckSeperated(
    const ContTL& poly0, 
    const ContTR& poly1, 
    const Vector<T, N>& axis, 
    std::enable_if_t<is_container_v<ContTL, ContTR> &&
    has_index_operator_v<ContTL, ContTR> && 
    are_same_v<Vector<T, N>, inner_type_t<ContTL>, inner_type_t<ContTR>>>* = 0)
{
    static constexpr T inf = std::numeric_limits<T>::infinity();
    T min0 = inf, max0 = -inf;
    for(std::size_t k = 0; k < poly0.size(); k++)
    {
        const T res = Dot(poly0[k], axis);
        min0 = std::min(min0, res);
        max0 = std::max(max0, res);
    }
    T min1 = inf, max1 = -inf;
    for(std::size_t p = 0; p < poly1.size(); p++)
    {
        const T res = Dot(poly1[p], axis);
        min1 = std::min(min1, res);
        max1 = std::max(max1, res);
    }
    return !(max1 >= min0 && max0 >= min1);
}

template <typename ContTL, typename ContTR, typename T = inner_type_t<inner_type_t<ContTL>>>
inline bool SATCheck(
    const ContTL& poly0,
    const ContTR& poly1,
    std::enable_if_t<is_container_v<ContTL, ContTR> &&
    has_index_operator_v<ContTL, ContTR> && 
    are_same_v<Vector<T, 2>, inner_type_t<ContTL>, inner_type_t<ContTR>>>* = 0)
{
    for(std::size_t i = 0; i < poly0.size(); i++)
    {
        const std::size_t j = (i + 1) % poly0.size();
        const Vector<T, 2> proj = {poly0[i].y - poly0[j].y, poly0[j].x - poly0[i].x};
        if(SATCheckSeperated(poly0, poly1, proj)) return false;
    }
    return true;
}

template <typename ContT0, typename ContT1, typename ContT2, typename T = inner_type_t<inner_type_t<ContT0>>>
inline bool SATOverlap(
    const ContT0& poly0, 
    const ContT1& poly1, 
    const ContT2& axes,
    std::enable_if_t<is_container_v<ContT0, ContT1, ContT2> 
    && has_index_operator_v<ContT0, ContT1, ContT2> 
    && are_same_v<Vector<T, 3>, inner_type_t<ContT0>, inner_type_t<ContT1>, inner_type_t<ContT2>>>* = 0)
{
    for(std::size_t i = 0; i < axes.size(); i++)
        if(SATCheckSeperated(poly0, poly1, axes[i]))
            return false;
    return true;
}

template <typename ContTL, typename ContTR, typename T = inner_type_t<inner_type_t<ContTL>>>
inline bool SATOverlap(
    const ContTL& poly0,
    const ContTR& poly1,
    std::enable_if_t<is_container_v<ContTL, ContTR> &&
    has_index_operator_v<ContTL, ContTR> && 
    are_same_v<Vector<T, 2>, inner_type_t<ContTL>, inner_type_t<ContTR>>>* = 0)
{
    return SATCheck(poly0, poly1) && SATCheck(poly1, poly0);
}

template <typename ContT, typename T, len_t N>
inline Vector<T, N> GetClosestPointOnPolygon(
    const ContT& poly, 
    const Vector<T, N>& vec,
    std::enable_if_t<is_container_v<ContT> &&
    has_index_operator_v<ContT> && 
    std::is_same_v<Vector<T, N>, inner_type_t<ContT>>>* = 0)
{
    T distance = std::numeric_limits<T>::infinity();
    Vector<T, N> res;
    for(std::size_t i = 0; i < poly.size(); i++)
    {
        const std::size_t j = (i + 1) % poly.size();
        const Vector<T, N> point = GetClosestPointOnLine(poly[i], poly[j], vec);
        const T mag = (point - vec).Mag();
        if(mag < distance)
        {
            res = point;
            distance = mag;
        }
    }
    return res;
}

template <typename ContT, typename T, len_t N>
inline T GetClosestDistanceToPolygon(
    const ContT& poly, 
    const Vector<T, N>& vec,
    std::enable_if_t<is_container_v<ContT> &&
    has_index_operator_v<ContT> && 
    std::is_same_v<Vector<T, N>, inner_type_t<ContT>>>* = 0)
{
    return (GetClosestPointOnPolygon(poly, vec) - vec).Mag();
}

template <typename T>
inline constexpr Vector<T, 3> GetSurfaceNormal(const Vector<T, 3>& pos0, const Vector<T, 3>& pos1, const Vector<T, 3>& pos2)
{
    return Cross(pos1 - pos0, pos2 - pos0).Norm();
}








namespace std
{
    template <typename T, len_t N>
    struct hash<Vector<T, N>>
    {
        size_t operator()(const Vector<T, N>& vec) const;
    };
    template <typename T, len_t R, len_t C>
    struct hash<Matrix<T, R, C>>
    {
        size_t operator()(const Matrix<T, R, C>& mat) const;
    };
    template <typename T>
    struct hash<Quaternion<T>>
    {
        size_t operator()(const Quaternion<T>& qua) const;
    };
}

#endif