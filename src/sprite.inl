#include "sprite.hpp"

static constexpr mat3 g_kGaussianBlurMatrix = {1, 2, 1, 2, 4, 2, 1, 2, 1};
static constexpr vec2 g_kCoordMap[3][3] = {
    vec2{-1.0f, -1.0f}, vec2{0.0f, -1.0f}, vec2{1.0f, -1.0f},
    vec2{-1.0f, 0.0f}, vec2{0.0f, 0.0f}, vec2{1.0f, 0.0f},
    vec2{-1.0f, 1.0f}, vec2{0.0f, 1.0f}, vec2{1.0f, 1.0f}};

inline Sprite::Sprite(int32_t w, int32_t h) : m_sprWidth(w), m_sprHeight(h)
{
    m_vecPixels.resize(m_sprWidth * m_sprHeight, Colors::Transparent);
}

inline Sprite::Sprite(const ivec2 &size) : Sprite(size.x, size.y)
{
    return;
}

inline Sprite::Sprite(const std::string &path)
{
    int channels;
    std::uint8_t *bytes = stbi_load(path.c_str(), &m_sprWidth, &m_sprHeight, &channels, 4);
    m_vecPixels.resize(m_sprWidth * m_sprHeight);
    memcpy(m_vecPixels.data(), bytes, 4 * m_sprWidth * m_sprHeight);
    stbi_image_free(bytes);
}

inline Sprite::Sprite(Decal &decal) : m_sprWidth(decal.GetWidth()), m_sprHeight(decal.GetHeight())
{
    m_vecPixels.resize(decal.GetWidth() * decal.GetHeight());
    glBindTexture(GL_TEXTURE_2D, decal.GetId());
    glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_vecPixels.data());
    glBindTexture(GL_TEXTURE_2D, 0);
}

inline void Sprite::SetPixel(std::int32_t x, std::int32_t y, const Color &color)
{
    if (!m_vecPixels.empty() && x >= 0 && x < m_sprWidth && y >= 0 && y < m_sprHeight)
        m_vecPixels[m_sprWidth * y + x] = color;
}

inline const Color &Sprite::GetPixel(std::int32_t x, std::int32_t y) const
{
    if (m_vecPixels.empty())
        return Colors::Transparent;
    switch (m_sprSampleMode)
    {
    case SampleMode::Wrap:
    {
        if (x < 0 || x >= m_sprWidth || y < 0 || y >= m_sprHeight)
            return Colors::Transparent;
    }
    break;
    case SampleMode::Repeat:
    {
        x = abs(x % m_sprWidth);
        y = abs(y % m_sprHeight);
    }
    break;
    case SampleMode::Clamp:
    {
        x = Clamp(x, 0, m_sprWidth - 1);
        y = Clamp(y, 0, m_sprHeight - 1);
    }
    break;
    }
    return m_vecPixels[m_sprWidth * y + x];
}

inline const Color Sprite::Sample(float x, float y) const
{
    return GetPixel(std::max<std::int32_t>(0, x * m_sprWidth), std::max<std::int32_t>(0, y * m_sprHeight));
}

inline void Sprite::SetPixel(const ivec2 &pos, const Color &color)
{
    SetPixel(pos.x, pos.y, color);
}

inline const Color &Sprite::GetPixel(const ivec2 &pos) const
{
    return GetPixel(pos.x, pos.y);
}

inline const Color Sprite::Sample(const vec2 &pos) const
{
    return Sample(pos.x, pos.y);
}

inline void Sprite::Scale(float sx, float sy)
{
    if (sx < 0.0f || sy < 0.0f)
        return;
    const float w = m_sprWidth * sx;
    const float h = m_sprHeight * sy;
    Sprite spr = Sprite(w, h);
    for (float x = 0; x < w; x++)
        for (float y = 0; y < h; y++)
        {
            std::int32_t ox = floor(x / sx);
            std::int32_t oy = floor(y / sy);
            spr.SetPixel((std::int32_t)(x), (std::int32_t)(y), GetPixel(ox, oy));
        }
    *this = std::move(spr);
}

inline void Sprite::Resize(std::int32_t w, std::int32_t h)
{
    Scale((float)w / (m_sprWidth ? m_sprWidth : 1), (float)h / (m_sprHeight ? m_sprHeight : 1));
}

inline void Sprite::Clear(const Color &color)
{
    for (Color &c : m_vecPixels)
        c = color;
}

inline void Sprite::Tint(const Color &color)
{
    for (Color &c : m_vecPixels)
        if (c.a != 0)
            c *= color;
}

inline void Sprite::Blur(float radius)
{
    Sprite spr = Sprite(m_sprWidth, m_sprHeight);
    spr.Clear(0);
    for (std::int32_t x = 0; x < m_sprWidth; x++)
        for (std::int32_t y = 0; y < m_sprHeight; y++)
        {
            vec4 col = vec4::UnitW();
            for (std::int32_t i = 0; i < 3; i++)
                for (std::int32_t j = 0; j < 3; j++)
                    col.rgb += g_kGaussianBlurMatrix[i][j] * ((vec4)Sample(vec2{x, y} / GetSize() + g_kCoordMap[i][j] / radius)).rgb / 9;
            spr.SetPixel(x, y, col);
        }
    *this = std::move(spr);
}

inline const std::int32_t &Sprite::GetWidth() const
{
    return m_sprWidth;
}

inline const std::int32_t &Sprite::GetHeight() const
{
    return m_sprHeight;
}

inline Color *Sprite::GetPixelData()
{
    return m_vecPixels.data();
}

inline const Color *Sprite::GetPixelData() const
{
    return &m_vecPixels[0];
}

inline const ivec2 Sprite::GetSize() const
{
    return {m_sprWidth, m_sprHeight};
}

inline float Sprite::GetAspectRatio() const
{
    return (float)m_sprWidth / m_sprHeight;
}

inline const Sprite::SampleMode &Sprite::GetSampleMode() const
{
    return m_sprSampleMode;
}

inline void Sprite::SetSampleMode(const Sprite::SampleMode &s)
{
    m_sprSampleMode = s;
}

inline const Rect<std::int32_t> Sprite::GetRect() const
{
    return {ivec2::Zero(), this->GetSize()};
}

inline void Sprite::Resize(const ivec2 &size)
{
    Resize(size.x, size.y);
}

inline void Sprite::Scale(const vec2 &scale)
{
    Scale(scale.x, scale.y);
}