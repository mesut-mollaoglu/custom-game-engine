#ifndef ANIMATOR_HPP
#define ANIMATOR_HPP

template <class SourceImageT> 
struct is_image : std::disjunction<
    std::is_same<SourceImageT, Sprite>, 
    std::is_same<SourceImageT, Decal>> {};

template <class SourceImageT>
inline constexpr bool is_image_v = is_image<SourceImageT>::value;

class Animation
{
public:
    enum class Style : std::uint8_t
    {
        PlayOnce,
        Repeat,
        PingPong
    };
protected:
    std::size_t m_idx = 0;
    float m_elapsedTime = 0.0f;
    float m_duration = 0.0f;
    bool m_playReverse = false;
    Style m_style = Style::Repeat;
public:
    Animation(float duration = 0.1f, const Style& style = Style::Repeat);
    void Update(const std::size_t& size, float delta);
    void Reset();
    bool HasFinishedPlaying(const std::size_t& size) const;
    void Reverse();
    void Reverse(bool reverse);
    const Style& GetStyle() const;
    void SetStyle(const Style& style);
    const std::size_t& GetIndex() const;
    void SetDuration(float duration);
    float GetDuration() const;
};

template <class SourceImageT, typename = std::enable_if_t<is_image_v<SourceImageT>>>
class PartialAnimator : public Animation {};

template <>
class PartialAnimator<Decal> : public Animation
{
private:
    Decal m_sourceImage;
    std::vector<Rect<float>> m_vecFrames;
    vec2 m_invImageSize;
    using Animation::Update;
    using Animation::HasFinishedPlaying;
public:
    std::size_t Size() const;
    void SetSourceImage(const Decal& dec);
    void SetSourceImage(const std::string& path);
    const Decal& GetSourceImage() const;
    void AddFrame(const Rect<std::int32_t>& src);
    void AddFrame(const ivec2& pos, const ivec2& size);
    Rect<float>& operator[](const std::size_t& idx);
    const Rect<float>& operator[](const std::size_t& idx) const;
    const Rect<float>& GetFrame() const;
    void Update(float delta);
    bool HasFinishedPlaying() const;
};

template <>
class PartialAnimator<Sprite> : public Animation
{
private:
    Sprite m_sourceImage;
    std::vector<Rect<std::int32_t>> m_vecFrames;
    using Animation::Update;
    using Animation::HasFinishedPlaying;
public:
    std::size_t Size() const;
    void SetSourceImage(const Sprite& spr);
    void SetSourceImage(const std::string& path);
    const Sprite& GetSourceImage() const;
    void AddFrame(const Rect<std::int32_t>& src);
    void AddFrame(const ivec2& pos, const ivec2& size);
    Rect<std::int32_t>& operator[](const std::size_t& idx);
    const Rect<std::int32_t>& operator[](const std::size_t& idx) const;
    const Rect<std::int32_t>& GetFrame() const;
    void Update(float delta);
    bool HasFinishedPlaying() const;
};

template <class SourceImageT, typename = std::enable_if_t<is_image_v<SourceImageT>>>
struct Frame {};

template <>
struct Frame<Sprite>
{
private:
    Sprite m_sourceImage;
    Rect<std::int32_t> m_sourceRect;
public:
    Frame(const Sprite& spr, const Rect<std::int32_t>& src = {0, 0});
    Frame(const std::string& path, const Rect<std::int32_t>& src = {0, 0});
public:
    const Sprite& GetImage() const;
    const Rect<std::int32_t>& GetSourceRect() const;
};

template <>
struct Frame<Decal>
{
private:
    Decal m_sourceImage;
    Rect<float> m_sourceRect;
public:
    Frame(const Decal& dec, const Rect<std::int32_t>& src = {0, 0});
    Frame(const std::string& path, const Rect<std::int32_t>& src = {0, 0});
public:
    const Decal& GetImage() const;
    const Rect<float>& GetSourceRect() const;
};

template <class SourceImageT>
class Animator : public Animation
{
private:
    std::vector<Frame<SourceImageT>> m_vecFrames;
    using Animation::Update;
    using Animation::HasFinishedPlaying;
public:
    std::size_t Size() const;
    void AddFrame(const std::string& path, const Rect<std::int32_t>& src = {0, 0});
    void AddFrame(const SourceImageT& image, const Rect<std::int32_t>& src = {0, 0});
    Frame<SourceImageT>& operator[](const std::size_t& index);
    const Frame<SourceImageT>& operator[](const std::size_t& index) const;
    const Frame<SourceImageT>& GetFrame() const;
    const SourceImageT& GetImage() const;
    const Rect<std::int32_t>& GetSourceRect() const;
    void Update(float delta);
    bool HasFinishedPlaying() const;
};

#endif