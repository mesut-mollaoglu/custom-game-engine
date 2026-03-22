inline Animation::Animation(float duration, const Animation::Style& style)
{
    m_duration = duration;
    m_style = style;
}

inline void Animation::Update(const std::size_t& size, float delta)
{
    switch(m_style)
    {
        case Style::Repeat:
        {
            m_elapsedTime += delta;
            m_idx = (std::size_t)(m_elapsedTime / m_duration) % size;
        }
        break;
        case Style::PlayOnce: 
        {
            m_elapsedTime += this->HasFinishedPlaying(size) ? 0.0f : delta;
            m_idx = std::min<std::size_t>(m_elapsedTime / m_duration, size - 1);
        }
        break;
        case Style::PingPong:
        {
            m_elapsedTime += delta;
            m_idx = std::min<std::size_t>(m_elapsedTime / m_duration, size - 1);
            if(this->HasFinishedPlaying(size))
            {
                m_elapsedTime = 0.0f;
                m_idx = 0;
                this->Reverse();
            }
        }
        break;
    }
    m_idx = m_playReverse ? size - 1 - m_idx : m_idx;
}

inline void Animation::Reset()
{
    m_playReverse = false;
    m_elapsedTime = 0.0f;
    m_idx = 0;
}

inline bool Animation::HasFinishedPlaying(const std::size_t& size) const
{
    return (m_playReverse && m_idx == 0) || (!m_playReverse && m_idx == size - 1);
}

inline void Animation::Reverse()
{
    m_playReverse = !m_playReverse;
}

inline void Animation::Reverse(bool reverse)
{
    m_playReverse = reverse;
}

inline const Animation::Style& Animation::GetStyle() const
{
    return m_style;
}

inline void Animation::SetStyle(const Animation::Style& style)
{
    m_style = style;
}

inline const std::size_t& Animation::GetIndex() const
{
    return m_idx;
}

inline void Animation::SetDuration(float duration)
{
    m_duration = duration;
}

inline float Animation::GetDuration() const
{
    return m_duration;
}

inline std::size_t PartialAnimator<Decal>::Size() const
{
    return m_vecFrames.size();
}

inline void PartialAnimator<Decal>::SetSourceImage(const Decal& dec)
{
    m_sourceImage = dec;
    m_invImageSize = 1.0f / dec.GetSize();
}

inline void PartialAnimator<Decal>::SetSourceImage(const std::string& path)
{
    m_sourceImage = Decal(path);
    m_invImageSize = 1.0f / m_sourceImage.GetSize();
}

inline const Decal& PartialAnimator<Decal>::GetSourceImage() const
{
    return m_sourceImage;
}

inline void PartialAnimator<Decal>::AddFrame(const Rect<std::int32_t>& src)
{
    m_vecFrames.emplace_back(src.pos, src.size * m_invImageSize);
}

inline void PartialAnimator<Decal>::AddFrame(const ivec2& pos, const ivec2& size)
{
    m_vecFrames.emplace_back(pos * m_invImageSize, size * m_invImageSize);
}

inline Rect<float>& PartialAnimator<Decal>::operator[](const std::size_t& idx)
{
    if(idx < m_vecFrames.size())
        return m_vecFrames[idx];
    else
        throw std::out_of_range("index out of range");
}

inline const Rect<float>& PartialAnimator<Decal>::operator[](const std::size_t& idx) const
{
    if(idx < m_vecFrames.size())
        return m_vecFrames[idx];
    else
        throw std::out_of_range("index out of range");
}

inline const Rect<float>& PartialAnimator<Decal>::GetFrame() const
{
    return operator[](m_idx);
}

inline void PartialAnimator<Decal>::Update(float delta)
{
    Update(m_vecFrames.size(), delta);
}

inline bool PartialAnimator<Decal>::HasFinishedPlaying() const
{
    return HasFinishedPlaying(m_vecFrames.size());
}

inline std::size_t PartialAnimator<Sprite>::Size() const
{
    return m_vecFrames.size();
}

inline void PartialAnimator<Sprite>::SetSourceImage(const Sprite& spr)
{
    m_sourceImage = spr;
}

inline void PartialAnimator<Sprite>::SetSourceImage(const std::string& path)
{
    m_sourceImage = Sprite(path);
}

inline const Sprite& PartialAnimator<Sprite>::GetSourceImage() const
{
    return m_sourceImage;
}

inline void PartialAnimator<Sprite>::AddFrame(const Rect<std::int32_t>& src)
{
    m_vecFrames.push_back(src);
}

inline void PartialAnimator<Sprite>::AddFrame(const ivec2& pos, const ivec2& size)
{
    m_vecFrames.emplace_back(pos, size);
}

inline Rect<std::int32_t>& PartialAnimator<Sprite>::operator[](const std::size_t& idx)
{
    if(idx < m_vecFrames.size())
        return m_vecFrames[idx];
    else
        throw std::out_of_range("index out of range");
}

inline const Rect<std::int32_t>& PartialAnimator<Sprite>::operator[](const std::size_t& idx) const
{
    if(idx < m_vecFrames.size())
        return m_vecFrames[idx];
    else
        throw std::out_of_range("index out of range");
}

inline const Rect<std::int32_t>& PartialAnimator<Sprite>::GetFrame() const
{
    return operator[](m_idx);
}

inline void PartialAnimator<Sprite>::Update(float delta)
{
    Update(m_vecFrames.size(), delta);
}

inline bool PartialAnimator<Sprite>::HasFinishedPlaying() const
{
    return HasFinishedPlaying(m_vecFrames.size());
}

inline Frame<Sprite>::Frame(const Sprite& spr, const Rect<std::int32_t>& src)
: m_sourceImage(spr), m_sourceRect(src.size == 0 && src.pos == 0 ? Rect<std::int32_t>{ivec2::Zero(), spr.GetSize()} : src) {}

inline Frame<Sprite>::Frame(const std::string& path, const Rect<std::int32_t>& src)
: m_sourceImage(path), m_sourceRect(src.size == 0 && src.pos == 0 ? Rect<std::int32_t>{ivec2::Zero(), m_sourceImage.GetSize()} : src) {}

inline const Sprite& Frame<Sprite>::GetImage() const
{
    return m_sourceImage;
}

inline const Rect<std::int32_t>& Frame<Sprite>::GetSourceRect() const
{
    return m_sourceRect;
}

inline Frame<Decal>::Frame(const Decal& dec, const Rect<std::int32_t>& src) : m_sourceImage(dec), 
m_sourceRect(src.size == 0 && src.pos == 0 ? Rect<float>{0.0f, 1.0f} : static_cast<Rect<float>>(src).Scale(Invert((vec2)dec.GetSize()))) {}

inline Frame<Decal>::Frame(const std::string& path, const Rect<std::int32_t>& src) : m_sourceImage(path), 
m_sourceRect(src.size == 0 && src.pos == 0 ? Rect<float>{0.0f, 1.0f} : static_cast<Rect<float>>(src).Scale(Invert((vec2)m_sourceImage.GetSize()))) {}

inline const Decal& Frame<Decal>::GetImage() const
{
    return m_sourceImage;
}

inline const Rect<float>& Frame<Decal>::GetSourceRect() const
{
    return m_sourceRect;
}

template <class SourceImageT>
inline std::size_t Animator<SourceImageT>::Size() const
{
    return m_vecFrames.size();
}

template <class SourceImageT>
inline void Animator<SourceImageT>::AddFrame(const std::string& path, const Rect<std::int32_t>& src)
{
    m_vecFrames.emplace_back(path, src);
}

template <class SourceImageT>
inline void Animator<SourceImageT>::AddFrame(const SourceImageT& image, const Rect<std::int32_t>& src) 
{
    m_vecFrames.emplace_back(image, src);
}

template <class SourceImageT>
inline Frame<SourceImageT>& Animator<SourceImageT>::operator[](const std::size_t& index) 
{
    if(index < m_vecFrames.size())
        return m_vecFrames[index];
    else
        throw std::out_of_range("index out of range");
}

template <class SourceImageT>
inline const Frame<SourceImageT>& Animator<SourceImageT>::operator[](const std::size_t& index) const
{
    if(index < m_vecFrames.size())
        return m_vecFrames[index];
    else
        throw std::out_of_range("index out of range");
}

template <class SourceImageT>
inline const Frame<SourceImageT>& Animator<SourceImageT>::GetFrame() const
{
    return m_vecFrames[m_idx];
}

template <class SourceImageT>
inline const SourceImageT& Animator<SourceImageT>::GetImage() const
{
    return m_vecFrames[m_idx].GetImage();
}

template <class SourceImageT>
inline const Rect<std::int32_t>& Animator<SourceImageT>::GetSourceRect() const
{
    return m_vecFrames[m_idx].GetSourceRect();
}

template <class SourceImageT>
inline void Animator<SourceImageT>::Update(float delta)
{
    Update(m_vecFrames.size(), delta);
}

template <class SourceImageT>
inline bool Animator<SourceImageT>::HasFinishedPlaying() const
{
    return HasFinishedPlaying(m_vecFrames.size());
}