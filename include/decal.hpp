#ifndef DECAL_HPP
#define DECAL_HPP

class Sprite;

class Decal
{
private:
    std::uint32_t m_decId = 0;
    std::int32_t m_decWidth = 0, m_decHeight = 0;
public:
    inline Decal() = default;
    inline Decal(const Decal& dec) = default;
    inline Decal(Decal&& dec) = default;
    inline Decal& operator=(const Decal& dec) = default;
    inline Decal& operator=(Decal&& dec) = default;
    Decal(const std::string& path);
    Decal(Sprite& spr);
public:
    std::uint32_t& GetId();
    const std::uint32_t& GetId() const;
    const std::int32_t& GetWidth() const;
    const std::int32_t& GetHeight() const;
    const ivec2 GetSize() const;
    const Rect<std::int32_t> GetRect() const;
    float GetAspectRatio() const;
public:
    void Update(Sprite& spr);
    void Resize(std::int32_t w, std::int32_t h);
    void Scale(float sx, float sy);
    void Resize(const ivec2& size);
    void Scale(const vec2& scale);
public:
    virtual ~Decal() {}
};

#endif