#ifndef COLOR_HPP
#define COLOR_HPP

#include <cstdint>
#include <iosfwd>
#include "linalg/swizzle.hpp"
#include "linalg/vector.hpp"

class Color
{
public:
    union
    {
        uint32_t color;
        struct { uint8_t r, g, b, a; };
        SWIZZLE2(uint8_t, r, g)
        SWIZZLE3(uint8_t, r, g, b)
        SWIZZLE4(uint8_t, r, g, b, a)
    };
public:
    constexpr Color();
    constexpr Color(uint32_t c);
    constexpr Color(const linalg::ucvec4& rgba);
    constexpr Color(const linalg::ucvec3& rgb, uint8_t a);
    constexpr Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
    template <typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>>
    constexpr Color(const linalg::Vector<T, 4>& vec);
    inline constexpr Color(const Color& col) = default;
    inline constexpr Color(Color&& col) = default;
    inline constexpr Color& operator=(Color&& col) = default;
    inline constexpr Color& operator=(const Color& col) = default;
public:
    friend constexpr Color operator*(const Color& lhs, float rhs);
    friend constexpr Color operator/(const Color& lhs, float rhs);
    friend constexpr Color operator+(const Color& lhs, float rhs);
    friend constexpr Color operator-(const Color& lhs, float rhs);
    friend constexpr Color operator*(const Color& lhs, uint8_t rhs);
    friend constexpr Color operator/(const Color& lhs, uint8_t rhs);
    friend constexpr Color operator+(const Color& lhs, uint8_t rhs);
    friend constexpr Color operator-(const Color& lhs, uint8_t rhs);
    friend constexpr Color operator*(const Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color operator/(const Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color operator+(const Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color operator-(const Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color operator-(const Color& lhs, const Color& rhs);
    friend constexpr Color operator+(const Color& lhs, const Color& rhs);
    friend constexpr Color operator*(const Color& lhs, const Color& rhs);
    friend constexpr Color operator/(const Color& lhs, const Color& rhs);
public:
    friend constexpr Color& operator/=(Color& lhs, float rhs);
    friend constexpr Color& operator*=(Color& lhs, float rhs);
    friend constexpr Color& operator+=(Color& lhs, float rhs);
    friend constexpr Color& operator-=(Color& lhs, float rhs);
    friend constexpr Color& operator+=(Color& lhs, uint8_t rhs);
    friend constexpr Color& operator-=(Color& lhs, uint8_t rhs);
    friend constexpr Color& operator*=(Color& lhs, uint8_t rhs);
    friend constexpr Color& operator/=(Color& lhs, uint8_t rhs);
    friend constexpr Color& operator/=(Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color& operator*=(Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color& operator+=(Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color& operator-=(Color& lhs, const linalg::vec4& rhs);
    friend constexpr Color& operator+=(Color& lhs, const Color& rhs);
    friend constexpr Color& operator-=(Color& lhs, const Color& rhs);
    friend constexpr Color& operator*=(Color& lhs, const Color& rhs);
    friend constexpr Color& operator/=(Color& lhs, const Color& rhs);
public:
    friend constexpr bool operator<(const Color& lhs, const Color& rhs);
    friend constexpr bool operator>(const Color& lhs, const Color& rhs);
    friend constexpr bool operator<=(const Color& lhs, const Color& rhs);
    friend constexpr bool operator>=(const Color& lhs, const Color& rhs);
    friend constexpr bool operator==(const Color& lhs, const Color& rhs);
    friend constexpr bool operator!=(const Color& lhs, const Color& rhs);
public:
    template <typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>>
    constexpr operator linalg::Vector<T, 4>() const; 
    template <typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>>
    constexpr operator linalg::Vector<T, 3>() const;
    friend std::ostream& operator<<(std::ostream& os, const Color& color);
    friend std::istream& operator>>(std::istream& is, Color& color);
public:
    constexpr Color Inverse() const;
    friend constexpr Color Lerp(const Color& lhs, const Color& rhs, double t);
    static Color Random();
};

namespace Colors
{
    extern inline const Color IndianRed;
    extern inline const Color LightCoral;
    extern inline const Color Salmon;
    extern inline const Color DarkSalmon;
    extern inline const Color LightSalmon;
    extern inline const Color FireBrick;
    extern inline const Color Red;
    extern inline const Color Green;
    extern inline const Color Blue;
    extern inline const Color White;
    extern inline const Color Black;
    extern inline const Color Yellow;
    extern inline const Color Orange;
    extern inline const Color Magenta;
    extern inline const Color Aqua;
    extern inline const Color Silver;
    extern inline const Color Gray;
    extern inline const Color DarkGray;
    extern inline const Color Purple;
    extern inline const Color Maroon;
    extern inline const Color Crimson;
    extern inline const Color DarkRed;
    extern inline const Color LightPink;
    extern inline const Color HotPink;
    extern inline const Color DeepPink;
    extern inline const Color MediumVioletRed;
    extern inline const Color PaleVioletRed;
    extern inline const Color Coral;
    extern inline const Color Tomato;
    extern inline const Color OrangeRed;
    extern inline const Color DarkOrange;
    extern inline const Color Gold;
    extern inline const Color LightYellow;
    extern inline const Color LemonChiffon;
    extern inline const Color LightGoldenrodYellow;
    extern inline const Color PapayaWhip;
    extern inline const Color Moccasin;
    extern inline const Color PeachPuff;
    extern inline const Color PaleGoldenrod;
    extern inline const Color Lavender;
    extern inline const Color Thistle;
    extern inline const Color Plum;
    extern inline const Color Violet;
    extern inline const Color Orchid;
    extern inline const Color Indigo;
    extern inline const Color DarkKhaki;
    extern inline const Color Khaki;
    extern inline const Color DarkGreen;
    extern inline const Color LimeGreen;
    extern inline const Color SkyBlue;
    extern inline const Color MidnightBlue;
    extern inline const Color Charcoal;
    extern inline const Color Onyx;
    extern inline const Color Licorice;
    extern inline const Color MatteBlack;
    extern inline const Color Transparent;
};

#endif