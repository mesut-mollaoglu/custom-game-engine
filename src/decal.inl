inline Decal::Decal(Sprite& spr) : m_decWidth(spr.GetWidth()), m_decHeight(spr.GetHeight())
{
    CreateTexture(m_decId, m_decWidth, m_decHeight);
    UpdateTexture(m_decId, m_decWidth, m_decHeight, spr.GetPixelData());
}

inline void Decal::Update(Sprite& spr)
{
    UpdateTexture(m_decId, m_decWidth, m_decHeight, spr.GetPixelData());
}

inline const ivec2 Decal::GetSize() const
{
    return {m_decWidth, m_decHeight};
}

inline Decal::Decal(const std::string& path)
{
    int channels;
    std::uint8_t* data = stbi_load(path.c_str(), &m_decWidth, &m_decHeight, &channels, 4);
    CreateTexture(m_decId, m_decWidth, m_decHeight);
    UpdateTexture(m_decId, m_decWidth, m_decHeight, data);
    stbi_image_free(data);
}

inline const std::int32_t& Decal::GetWidth() const
{
    return m_decWidth;
}

inline const std::int32_t& Decal::GetHeight() const
{
    return m_decHeight;
}

inline const std::uint32_t& Decal::GetId() const
{
    return m_decId;
}

inline std::uint32_t& Decal::GetId()
{
    return m_decId;
}

inline void Decal::Resize(std::int32_t w, std::int32_t h)
{
    Sprite spr = *this;
    spr.Resize(w, h);
    *this = spr;
}

inline void Decal::Scale(float sx, float sy)
{
    this->Resize(m_decWidth * sx, m_decHeight * sy);
}

inline void Decal::Resize(const ivec2& size)
{
    Resize(size.x, size.y);
}

inline void Decal::Scale(const vec2& scale)
{
    Scale(scale.x, scale.y);
}

inline const Rect<std::int32_t> Decal::GetRect() const
{
    return {ivec2::Zero(), this->GetSize()};
}

inline float Decal::GetAspectRatio() const
{
    return (float)m_decWidth / m_decHeight;
}