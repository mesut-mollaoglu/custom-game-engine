inline constexpr Color::Color() : r(0), g(0), b(0), a(255) {}

inline constexpr Color::Color(std::uint32_t c) : color(ReverseBytes(c)) {}

inline constexpr Color::Color(const ucvec4& rgba) : rgba(rgba) {}

inline constexpr Color::Color(const ucvec3& rgb, std::uint8_t a) : rgb(rgb) {this->a = a;}

inline constexpr Color::Color(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a) : r(r), g(g), b(b), a(a) {}

template <typename T, typename>
inline constexpr Color::Color(const Vector<T, 4>& vec) : rgba(Clamp<T, 4>(vec, T(0), T(1)) * 255) {}

inline constexpr Color operator*(const Color& lhs, float rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb * rhs, 0, 255), lhs.a};
}

inline constexpr Color operator/(const Color& lhs, float rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb / rhs, 0, 255), lhs.a};
}

inline constexpr Color operator+(const Color& lhs, float rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb + rhs * 255, 0, 255), lhs.a};
}

inline constexpr Color operator-(const Color& lhs, float rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb - rhs * 255, 0, 255), lhs.a};
}

inline constexpr Color operator*(const Color& lhs, const vec4& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb * rhs.rgb, 0, 255), lhs.a};
}

inline constexpr Color operator/(const Color& lhs, const vec4& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb / rhs.rgb, 0, 255), lhs.a};
}

inline constexpr Color operator+(const Color& lhs, const vec4& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb + rhs.rgb * 255, 0, 255), lhs.a};
}

inline constexpr Color operator-(const Color& lhs, const vec4& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb - rhs.rgb * 255, 0, 255), lhs.a};
}

inline constexpr Color operator*(const Color& lhs, std::uint8_t rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb * rhs / 255, 0, 255), lhs.a};
}

inline constexpr Color operator/(const Color& lhs, std::uint8_t rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb / rhs * 255, 0, 255), lhs.a};
}

inline constexpr Color operator+(const Color& lhs, std::uint8_t rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb + rhs, 0, 255), lhs.a};
}

inline constexpr Color operator-(const Color& lhs, std::uint8_t rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb - rhs, 0, 255), lhs.a};
}

inline constexpr Color operator-(const Color& lhs, const Color& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb - rhs.rgb, 0, 255), lhs.a};
}

inline constexpr Color operator+(const Color& lhs, const Color& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb + rhs.rgb, 0, 255), lhs.a};
}

inline constexpr Color operator*(const Color& lhs, const Color& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb * rhs.rgb / 255, 0, 255), lhs.a};
}

inline constexpr Color operator/(const Color& lhs, const Color& rhs)
{
    return ucvec4{Clamp<int, 3>(lhs.rgb / rhs.rgb * 255, 0, 255), lhs.a};
}

inline constexpr Color& operator/=(Color& lhs, float rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb / rhs, 0, 255);
    return lhs;
}

inline constexpr Color& operator*=(Color& lhs, float rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb * rhs, 0, 255);
    return lhs;
}

inline constexpr Color& operator+=(Color& lhs, float rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb + rhs * 255, 0, 255);
    return lhs;
}

inline constexpr Color& operator-=(Color& lhs, float rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb - rhs * 255, 0, 255);
    return lhs;
}

inline constexpr Color& operator/=(Color& lhs, const vec4& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb / rhs.rgb, 0, 255);
    return lhs;
}

inline constexpr Color& operator*=(Color& lhs, const vec4& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb * rhs.rgb, 0, 255);
    return lhs;
}

inline constexpr Color& operator+=(Color& lhs, const vec4& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb + rhs.rgb * 255, 0, 255);
    return lhs;
}

inline constexpr Color& operator-=(Color& lhs, const vec4& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb - rhs.rgb * 255, 0, 255);
    return lhs;
}

inline constexpr Color& operator+=(Color& lhs, std::uint8_t rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb + rhs, 0, 255);
    return lhs;
}

inline constexpr Color& operator-=(Color& lhs, std::uint8_t rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb - rhs, 0, 255);
    return lhs;
}

inline constexpr Color& operator*=(Color& lhs, std::uint8_t rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb * rhs / 255, 0, 255);
    return lhs;
}

inline constexpr Color& operator/=(Color& lhs, std::uint8_t rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb / rhs * 255, 0, 255);
    return lhs;
}

inline constexpr Color& operator+=(Color& lhs, const Color& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb + rhs.rgb, 0, 255);
    return lhs;
}

inline constexpr Color& operator-=(Color& lhs, const Color& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb - rhs.rgb, 0, 255);
    return lhs;
}

inline constexpr Color& operator*=(Color& lhs, const Color& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb * rhs.rgb / 255, 0, 255);
    return lhs;
}

inline constexpr Color& operator/=(Color& lhs, const Color& rhs)
{
    lhs.rgb = Clamp<int, 3>(lhs.rgb / rhs.rgb * 255, 0, 255);
    return lhs;
}

inline constexpr bool operator<(const Color& lhs, const Color& rhs)
{
    return (lhs.rgb < rhs.rgb && lhs.a <= rhs.a);
}

inline constexpr bool operator>(const Color& lhs, const Color& rhs)
{
    return (lhs.rgb > rhs.rgb && lhs.a >= rhs.a);
}

inline constexpr bool operator<=(const Color& lhs, const Color& rhs)
{
    return lhs.rgba <= rhs.rgba;
}

inline constexpr bool operator>=(const Color& lhs, const Color& rhs)
{
    return lhs.rgba >= rhs.rgba;
}

inline constexpr bool operator==(const Color& lhs, const Color& rhs)
{
    return lhs.color == rhs.color;
}

inline constexpr bool operator!=(const Color& lhs, const Color& rhs)
{
    return lhs.color != rhs.color;
}

template <typename T, typename>
inline constexpr Color::operator Vector<T, 4>() const 
{
    return rgba / static_cast<T>(255);
}

template <typename T, typename>
inline constexpr Color::operator Vector<T, 3>() const
{
    return rgb / static_cast<T>(255);
}

inline std::ostream& operator<<(std::ostream& os, const Color& color)
{
    return os << static_cast<ivec4>(color.rgba);
}

inline std::istream& operator>>(std::istream& is, Color& color)
{
    return is >> color.rgba;
}

inline constexpr Color Color::Inverse() const
{
    return ucvec4{255 - rgb, a};
}

inline constexpr Color Lerp(const Color& lhs, const Color& rhs, double t)
{
    return ucvec4{Clamp<int, 4>(Lerp(lhs.rgba, rhs.rgba, t), 0, 255)};
}

inline Color Color::Random()
{
    return ucvec4::Random(0, 255);
}

namespace Colors
{
    inline constexpr Color IndianRed = {205, 92, 92, 255};
    inline constexpr Color LightCoral = {240, 128, 128, 255};
    inline constexpr Color Salmon = {250, 128, 114, 255};
    inline constexpr Color DarkSalmon = {233, 150, 122, 255};
    inline constexpr Color LightSalmon = {255, 160, 122, 255};
    inline constexpr Color FireBrick = {178, 34, 34, 255};
    inline constexpr Color Red = {255, 0, 0, 255};
    inline constexpr Color Green = {0, 255, 0, 255};
    inline constexpr Color Blue = {0, 0, 255, 255};
    inline constexpr Color White = {255, 255, 255, 255};
    inline constexpr Color Black = {0, 0, 0, 255};
    inline constexpr Color Yellow = {255, 255, 0, 255};
    inline constexpr Color Orange = {255, 165, 0, 255};
    inline constexpr Color Magenta = {255, 0, 255, 255};
    inline constexpr Color Aqua = {0, 255, 255, 255};
    inline constexpr Color Silver = {192, 192, 192, 255};
    inline constexpr Color Gray = {128, 128, 128, 255};
    inline constexpr Color DarkGray = {169, 169, 169, 255};
    inline constexpr Color Purple = {128, 0, 128, 255};
    inline constexpr Color Maroon = {128, 0, 0, 255};
    inline constexpr Color Crimson = {220, 20, 60, 255};
    inline constexpr Color DarkRed = {139, 0, 0, 255};
    inline constexpr Color LightPink = {255, 182, 193, 255};
    inline constexpr Color HotPink = {255, 105, 180, 255};
    inline constexpr Color DeepPink = {255, 20, 147, 255};
    inline constexpr Color MediumVioletRed = {199, 21, 133, 255};
    inline constexpr Color PaleVioletRed = {219, 112, 147, 255};
    inline constexpr Color Coral = {255, 127, 80, 255};
    inline constexpr Color Tomato = {255, 99, 71, 255};
    inline constexpr Color OrangeRed = {255, 69, 0, 255};
    inline constexpr Color DarkOrange = {255, 140, 0, 255};
    inline constexpr Color Gold = {255, 215, 0, 255};
    inline constexpr Color LightYellow = {255, 255, 224, 255};
    inline constexpr Color LemonChiffon = {255, 250, 205, 255};
    inline constexpr Color LightGoldenrodYellow = {250, 250, 210, 255};
    inline constexpr Color PapayaWhip = {255, 239, 213, 255};
    inline constexpr Color Moccasin = {255, 228, 181, 255};
    inline constexpr Color PeachPuff = {255, 218, 185, 255};
    inline constexpr Color PaleGoldenrod = {238, 232, 170, 255};
    inline constexpr Color Lavender = {230, 230, 250, 255};
    inline constexpr Color Thistle = {216, 191, 216, 255};
    inline constexpr Color Plum = {221, 160, 221, 255};
    inline constexpr Color Violet = {238, 130, 238, 255};
    inline constexpr Color Orchid = {218, 112, 214, 255};
    inline constexpr Color Indigo = {75, 0, 130, 255};
    inline constexpr Color DarkKhaki = {189, 183, 107, 255};
    inline constexpr Color Khaki = {240, 230, 140, 255};
    inline constexpr Color DarkGreen = {0, 100, 0, 255};
    inline constexpr Color LimeGreen = {50, 205, 50, 255};
    inline constexpr Color SkyBlue = {135, 206, 235, 255};
    inline constexpr Color MidnightBlue = {25, 25, 112, 255};
    inline constexpr Color Charcoal = {54, 69, 79, 255};
    inline constexpr Color Onyx = {53, 57, 53, 255};
    inline constexpr Color Licorice = {27, 18, 18, 255};
    inline constexpr Color MatteBlack = {40, 40, 43, 255};
    inline constexpr Color Transparent = {0, 0, 0, 0};
};