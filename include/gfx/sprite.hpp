#ifndef SPRITE_HPP
#define SPRITE_HPP

#include <cstdint>
#include <vector>
#include <string>
#include "linalg/vector.hpp"
#include "linalg/rect.hpp"

class Color;
class Decal;

class Sprite
{
public:
    enum class SampleMode : uint8_t
    {
        Wrap,
        Repeat,
        Clamp
    };
protected:
    SampleMode m_sprSampleMode = SampleMode::Wrap;
    int32_t m_sprWidth = 0, m_sprHeight = 0;
    std::vector<Color> m_vecPixels;
public:
    inline Sprite(const Sprite& spr) = default;
    inline Sprite(Sprite&& spr) = default;
    inline Sprite& operator=(const Sprite& spr) = default;
    inline Sprite& operator=(Sprite&& spr) = default;
public:
    Sprite(int32_t w = 0, int32_t h = 0);
    Sprite(const linalg::ivec2& size);
    Sprite(const std::string& path);
    Sprite(Decal& decal);
public:
    void SetPixel(int32_t x, int32_t y, const Color& color);
    void SetPixel(const linalg::ivec2& pos, const Color& color);
    const Color& GetPixel(int32_t x, int32_t y) const;
    const Color& GetPixel(const linalg::ivec2& pos) const;
    const Color Sample(float x, float y) const;
    const Color Sample(const linalg::vec2& pos) const;
    const Color* GetPixelData() const;
    Color* GetPixelData();
public:
    const SampleMode& GetSampleMode() const;
    void SetSampleMode(const SampleMode& s);
    const int32_t& GetWidth() const;
    const int32_t& GetHeight() const;
    const linalg::Rect<int32_t> GetRect() const;
    const linalg::ivec2 GetSize() const;
    float GetAspectRatio() const;
public:
    void Clear(const Color& color);
    void Resize(int32_t w, int32_t h);
    void Scale(float sx, float sy);
    void Resize(const linalg::ivec2& size);
    void Scale(const linalg::vec2& scale);
    void Tint(const Color& color);
    void Blur(float radius = 60.0f);
public:
    virtual ~Sprite() {}
};

#endif