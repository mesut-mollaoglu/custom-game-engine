#include "window.hpp"

inline constexpr linalg::vec3 g_kDefaultUpVector = linalg::vec3::Up();
inline constexpr linalg::vec3 g_kDefaultCameraPos = {0.0f, 0.0f, 5.0f};
inline constexpr linalg::ivec2 g_kDefaultFontSize = {8, 13};

static constexpr uint8_t g_kDefaultFontData[g_kNumCharacters][13] = {
{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18},
{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x36, 0x36, 0x36},
{0x00, 0x00, 0x00, 0x66, 0x66, 0xff, 0x66, 0x66, 0xff, 0x66, 0x66, 0x00, 0x00},
{0x00, 0x00, 0x18, 0x7e, 0xff, 0x1b, 0x1f, 0x7e, 0xf8, 0xd8, 0xff, 0x7e, 0x18},
{0x00, 0x00, 0x0e, 0x1b, 0xdb, 0x6e, 0x30, 0x18, 0x0c, 0x76, 0xdb, 0xd8, 0x70},
{0x00, 0x00, 0x7f, 0xc6, 0xcf, 0xd8, 0x70, 0x70, 0xd8, 0xcc, 0xcc, 0x6c, 0x38},
{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x1c, 0x0c, 0x0e},
{0x00, 0x00, 0x0c, 0x18, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x18, 0x0c},
{0x00, 0x00, 0x30, 0x18, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x18, 0x30},
{0x00, 0x00, 0x00, 0x00, 0x99, 0x5a, 0x3c, 0xff, 0x3c, 0x5a, 0x99, 0x00, 0x00},
{0x00, 0x00, 0x00, 0x18, 0x18, 0x18, 0xff, 0xff, 0x18, 0x18, 0x18, 0x00, 0x00},
{0x00, 0x00, 0x30, 0x18, 0x1c, 0x1c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x60, 0x60, 0x30, 0x30, 0x18, 0x18, 0x0c, 0x0c, 0x06, 0x06, 0x03, 0x03},
{0x00, 0x00, 0x3c, 0x66, 0xc3, 0xe3, 0xf3, 0xdb, 0xcf, 0xc7, 0xc3, 0x66, 0x3c},
{0x00, 0x00, 0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x78, 0x38, 0x18},
{0x00, 0x00, 0xff, 0xc0, 0xc0, 0x60, 0x30, 0x18, 0x0c, 0x06, 0x03, 0xe7, 0x7e},
{0x00, 0x00, 0x7e, 0xe7, 0x03, 0x03, 0x07, 0x7e, 0x07, 0x03, 0x03, 0xe7, 0x7e},
{0x00, 0x00, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0xff, 0xcc, 0x6c, 0x3c, 0x1c, 0x0c},
{0x00, 0x00, 0x7e, 0xe7, 0x03, 0x03, 0x07, 0xfe, 0xc0, 0xc0, 0xc0, 0xc0, 0xff},
{0x00, 0x00, 0x7e, 0xe7, 0xc3, 0xc3, 0xc7, 0xfe, 0xc0, 0xc0, 0xc0, 0xe7, 0x7e},
{0x00, 0x00, 0x30, 0x30, 0x30, 0x30, 0x18, 0x0c, 0x06, 0x03, 0x03, 0x03, 0xff},
{0x00, 0x00, 0x7e, 0xe7, 0xc3, 0xc3, 0xe7, 0x7e, 0xe7, 0xc3, 0xc3, 0xe7, 0x7e},
{0x00, 0x00, 0x7e, 0xe7, 0x03, 0x03, 0x03, 0x7f, 0xe7, 0xc3, 0xc3, 0xe7, 0x7e},
{0x00, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x30, 0x18, 0x1c, 0x1c, 0x00, 0x00, 0x1c, 0x1c, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x06, 0x0c, 0x18, 0x30, 0x60, 0xc0, 0x60, 0x30, 0x18, 0x0c, 0x06},
{0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x60, 0x30, 0x18, 0x0c, 0x06, 0x03, 0x06, 0x0c, 0x18, 0x30, 0x60},
{0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x18, 0x0c, 0x06, 0x03, 0xc3, 0xc3, 0x7e},
{0x00, 0x00, 0x3f, 0x60, 0xcf, 0xdb, 0xd3, 0xdd, 0xc3, 0x7e, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xc3, 0xc3, 0xc3, 0xc3, 0xff, 0xc3, 0xc3, 0xc3, 0x66, 0x3c, 0x18},
{0x00, 0x00, 0xfe, 0xc7, 0xc3, 0xc3, 0xc7, 0xfe, 0xc7, 0xc3, 0xc3, 0xc7, 0xfe},
{0x00, 0x00, 0x7e, 0xe7, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xe7, 0x7e},
{0x00, 0x00, 0xfc, 0xce, 0xc7, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc7, 0xce, 0xfc},
{0x00, 0x00, 0xff, 0xc0, 0xc0, 0xc0, 0xc0, 0xfc, 0xc0, 0xc0, 0xc0, 0xc0, 0xff},
{0x00, 0x00, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xfc, 0xc0, 0xc0, 0xc0, 0xff},
{0x00, 0x00, 0x7e, 0xe7, 0xc3, 0xc3, 0xcf, 0xc0, 0xc0, 0xc0, 0xc0, 0xe7, 0x7e},
{0x00, 0x00, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xff, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3},
{0x00, 0x00, 0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x7e},
{0x00, 0x00, 0x7c, 0xee, 0xc6, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06},
{0x00, 0x00, 0xc3, 0xc6, 0xcc, 0xd8, 0xf0, 0xe0, 0xf0, 0xd8, 0xcc, 0xc6, 0xc3},
{0x00, 0x00, 0xff, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0},
{0x00, 0x00, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xdb, 0xff, 0xff, 0xe7, 0xc3},
{0x00, 0x00, 0xc7, 0xc7, 0xcf, 0xcf, 0xdf, 0xdb, 0xfb, 0xf3, 0xf3, 0xe3, 0xe3},
{0x00, 0x00, 0x7e, 0xe7, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xe7, 0x7e},
{0x00, 0x00, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xfe, 0xc7, 0xc3, 0xc3, 0xc7, 0xfe},
{0x00, 0x00, 0x3f, 0x6e, 0xdf, 0xdb, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0x66, 0x3c},
{0x00, 0x00, 0xc3, 0xc6, 0xcc, 0xd8, 0xf0, 0xfe, 0xc7, 0xc3, 0xc3, 0xc7, 0xfe},
{0x00, 0x00, 0x7e, 0xe7, 0x03, 0x03, 0x07, 0x7e, 0xe0, 0xc0, 0xc0, 0xe7, 0x7e},
{0x00, 0x00, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0xff},
{0x00, 0x00, 0x7e, 0xe7, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3},
{0x00, 0x00, 0x18, 0x3c, 0x3c, 0x66, 0x66, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3},
{0x00, 0x00, 0xc3, 0xe7, 0xff, 0xff, 0xdb, 0xdb, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3},
{0x00, 0x00, 0xc3, 0x66, 0x66, 0x3c, 0x3c, 0x18, 0x3c, 0x3c, 0x66, 0x66, 0xc3},
{0x00, 0x00, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3c, 0x3c, 0x66, 0x66, 0xc3},
{0x00, 0x00, 0xff, 0xc0, 0xc0, 0x60, 0x30, 0x7e, 0x0c, 0x06, 0x03, 0x03, 0xff},
{0x00, 0x00, 0x3c, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x3c},
{0x00, 0x03, 0x03, 0x06, 0x06, 0x0c, 0x0c, 0x18, 0x18, 0x30, 0x30, 0x60, 0x60},
{0x00, 0x00, 0x3c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x3c},
{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc3, 0x66, 0x3c, 0x18},
{0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x38, 0x30, 0x70},
{0x00, 0x00, 0x7f, 0xc3, 0xc3, 0x7f, 0x03, 0xc3, 0x7e, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xfe, 0xc3, 0xc3, 0xc3, 0xc3, 0xfe, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0},
{0x00, 0x00, 0x7e, 0xc3, 0xc0, 0xc0, 0xc0, 0xc3, 0x7e, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x7f, 0xc3, 0xc3, 0xc3, 0xc3, 0x7f, 0x03, 0x03, 0x03, 0x03, 0x03},
{0x00, 0x00, 0x7f, 0xc0, 0xc0, 0xfe, 0xc3, 0xc3, 0x7e, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x30, 0x30, 0x30, 0x30, 0x30, 0xfc, 0x30, 0x30, 0x30, 0x33, 0x1e},
{0x7e, 0xc3, 0x03, 0x03, 0x7f, 0xc3, 0xc3, 0xc3, 0x7e, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xfe, 0xc0, 0xc0, 0xc0, 0xc0},
{0x00, 0x00, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00, 0x00, 0x18, 0x00},
{0x38, 0x6c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x00, 0x00, 0x0c, 0x00},
{0x00, 0x00, 0xc6, 0xcc, 0xf8, 0xf0, 0xd8, 0xcc, 0xc6, 0xc0, 0xc0, 0xc0, 0xc0},
{0x00, 0x00, 0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x78},
{0x00, 0x00, 0xdb, 0xdb, 0xdb, 0xdb, 0xdb, 0xdb, 0xfe, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0xfc, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x7c, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0x7c, 0x00, 0x00, 0x00, 0x00},
{0xc0, 0xc0, 0xc0, 0xfe, 0xc3, 0xc3, 0xc3, 0xc3, 0xfe, 0x00, 0x00, 0x00, 0x00},
{0x03, 0x03, 0x03, 0x7f, 0xc3, 0xc3, 0xc3, 0xc3, 0x7f, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xe0, 0xfe, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xfe, 0x03, 0x03, 0x7e, 0xc0, 0xc0, 0x7f, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x1c, 0x36, 0x30, 0x30, 0x30, 0x30, 0xfc, 0x30, 0x30, 0x30, 0x00},
{0x00, 0x00, 0x7e, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x18, 0x3c, 0x3c, 0x66, 0x66, 0xc3, 0xc3, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xc3, 0xe7, 0xff, 0xdb, 0xc3, 0xc3, 0xc3, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xc3, 0x66, 0x3c, 0x18, 0x3c, 0x66, 0xc3, 0x00, 0x00, 0x00, 0x00},
{0xc0, 0x60, 0x60, 0x30, 0x18, 0x3c, 0x66, 0x66, 0xc3, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0xff, 0x60, 0x30, 0x18, 0x0c, 0x06, 0xff, 0x00, 0x00, 0x00, 0x00},
{0x00, 0x00, 0x0f, 0x18, 0x18, 0x18, 0x38, 0xf0, 0x38, 0x18, 0x18, 0x18, 0x0f},
{0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18},
{0x00, 0x00, 0xf0, 0x18, 0x18, 0x18, 0x1c, 0x0f, 0x1c, 0x18, 0x18, 0x18, 0xf0},
{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x8f, 0xf1, 0x60, 0x00, 0x00, 0x00}};

inline constexpr float GetHorizontalCharSize(char c, float size)
{
    if(c == '\t')
        return g_kDefaultTabSpace * size;
    else
        return (g_kDefaultFontSize.x + 1) * size;
}

inline vec2 GetStringSize(const std::string& text, float sx, float sy)
{
    vec2 res = {0, g_kDefaultFontSize.y};
    float buffer = 0;
    for(char c : text)
    {
        if(c == '\n')
        {
            res.w = std::max(res.w, buffer);
            res.h += g_kDefaultFontSize.y + 1;
            buffer = 0;
        }
        else if(c == '\v')
        {
            res.w = std::max(res.w, buffer);
            res.h += g_kDefaultVerticalTabSpace;
            buffer = 0;
        }
        else
            buffer += GetHorizontalCharSize(c, sx);
    }
    return {std::max(res.w, buffer), res.h * sy};
}

inline vec2 GetStringSize(const std::string& text, const vec2& scale)
{
    return GetStringSize(text, scale.x, scale.y);
}

inline vec2 ScreenToWorldSize(const vec2& size, const vec2& scrSize)
{
    return {
        size.w * 2.0f / scrSize.w,
        size.h * 2.0f / scrSize.h
    };
}

inline ivec2 WorldToScreenSize(const vec2& size, const vec2& scrSize)
{
    return {
        size.w * scrSize.w * 0.5f,
        size.h * scrSize.h * 0.5f
    };
}

inline vec2 ScreenToWorldPos(const vec2& pos, const vec2& scrSize)
{
    return {
        pos.x * 2.0f / scrSize.w - 1.0f,
        -pos.y * 2.0f / scrSize.h + 1.0f
    };
}

inline ivec2 WorldToScreenPos(const vec2& pos, const vec2& scrSize)
{
    return {
        (pos.x + 1.0f) * scrSize.w * 0.5f,
        (-pos.y + 1.0f) * scrSize.h * 0.5f
    };
}

inline Framebuffer::Framebuffer(const std::vector<GLenum>& attachments, std::int32_t width, std::int32_t height) : width(width), height(height)
{
    Build(attachments);
}

inline Framebuffer::Framebuffer(const GLenum& attachment, std::int32_t width, std::int32_t height) : width(width), height(height)
{
    Build({attachment});
}

inline void Framebuffer::Bind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, id);
}

inline Timer::Timer()
{
    now = steady_clock::now();
}

inline const float& Timer::GetDeltaTime() const
{
    return m_deltaTime;
}

inline void Timer::Update()
{
    m_deltaTime = std::chrono::duration<float>(steady_clock::now() - now).count();
    now = steady_clock::now();
}

inline Layer::Layer(std::int32_t width, std::int32_t height)
{
    m_sprWidth = width;
    m_sprHeight = height;
    m_vecPixels.resize(width * height, Colors::Transparent);
    CreateTexture(m_layerId, width, height);
}

inline Layer::Layer(const ivec2& size) : Layer(size.x, size.y)
{
    return;
}

inline std::uint32_t& Layer::GetId()
{
    return m_layerId;
}

inline const std::uint32_t& Layer::GetId() const
{
    return m_layerId;
}

inline bool Layer::IsCameraEnabled() const
{
    return m_camEnabled;
}

Frustum<float>& Camera::GetFrustum()
{
    return m_camFrustum;
}

const float& Camera::GetNearPlane() const
{
    return m_nearPlane;
}

const float& Camera::GetFarPlane() const
{
    return m_farPlane;
}

const mat4& Camera::GetViewMatrix() const
{
    return m_matView;
}

const mat4& Camera::GetProjMatrix() const
{
    return m_matProj;
}

inline Window* Camera::GetWindowHandle()
{
    return m_windowHandle;
}

inline PerspCamera::PerspCamera(Window* window, float near, float far, float fov) : m_fieldOfView(fov)
{
    m_farPlane = far;
    m_nearPlane = near;
    m_windowHandle = window;
    m_prevMousePos = m_windowHandle->GetMousePos();
    m_matProj = mat4::Perspective(window->GetAspectRatio(), fov, near, far);
    this->Reset();
}

inline void PerspCamera::Reset()
{
    dir = {0.0f, 0.0f, -pi<float> * 0.5f};
    pos = g_kDefaultCameraPos;
    UpdateInternal();
}

inline void PerspCamera::Update()
{
    switch(m_camUpdateMode)
    {
        case PerspCamera::Mode::FirstPerson:
        {
            const vec2 offset = (m_windowHandle->GetMousePos() - m_prevMousePos) * sensitivity * m_windowHandle->GetDeltaTime();
            dir.pitch = Clamp(dir.pitch - offset.y, -halfPi<float>, halfPi<float>); 
            dir.yaw += offset.x;
            if(m_windowHandle->GetKey(GLFW_KEY_UP) == Key::Held)
                pos += forward * speed * m_windowHandle->GetDeltaTime();
            if(m_windowHandle->GetKey(GLFW_KEY_DOWN) == Key::Held)
                pos -= forward * speed * m_windowHandle->GetDeltaTime();
            if(m_windowHandle->GetKey(GLFW_KEY_RIGHT) == Key::Held)
                pos += right * speed * m_windowHandle->GetDeltaTime();
            if(m_windowHandle->GetKey(GLFW_KEY_LEFT) == Key::Held)
                pos -= right * speed * m_windowHandle->GetDeltaTime();
            m_prevMousePos = m_windowHandle->GetMousePos();
        }
        break;
        case PerspCamera::Mode::ThirdPerson:

        break;
        case PerspCamera::Mode::Custom:
            if(m_camUpdateFunc)
                m_camUpdateFunc(this);
        break;
    }
    UpdateInternal();
}

inline void PerspCamera::UpdateInternal()
{
    forward = vec3
    {
        std::cos(dir.yaw) * std::cos(dir.pitch), 
        std::sin(dir.pitch), 
        std::sin(dir.yaw) * std::cos(dir.pitch)
    }.Norm();
    right = Cross(forward, g_kDefaultUpVector).Norm();
    up = Cross(right, forward).Norm();
    m_matView = mat4::LookAt(pos, pos + forward, up);
    m_camFrustum.SetMatrix(m_matProj * m_matView);
}

inline void PerspCamera::SetCameraUpdateMode(const Mode& mode)
{
    m_camUpdateMode = mode;
}

inline void PerspCamera::SetCameraUpdateFunction(std::function<void(PerspCamera*)>&& f)
{
    m_camUpdateFunc = std::move(f);
}

inline const float& PerspCamera::GetFieldOfView() const
{
    return m_fieldOfView;
}

inline void PerspCamera::SetFieldOfView(const float& f)
{
    m_fieldOfView = f;
    m_matProj = mat4::Perspective(m_windowHandle->GetAspectRatio(), f, m_nearPlane, m_farPlane);
    m_camFrustum.SetMatrix(m_matProj * m_matView);
}

inline OrthoCamera::OrthoCamera(Window* window, float near, float far)
{
    m_windowHandle = window;
    m_nearPlane = near;
    m_farPlane = far;
    m_matProj = mat4::Orthographic(1.0f, -1.0f, -1.0f, 1.0f, near, far);
    this->Reset();
}

inline void OrthoCamera::Update()
{
    if(m_camUpdateFunc != nullptr)
    {
        m_camUpdateFunc(this);
        UpdateInternal();
    }
}

inline void OrthoCamera::Reset()
{
    pos = -g_kDefaultCameraPos;
    UpdateInternal();
}

inline void OrthoCamera::UpdateInternal()
{
    m_matView = GetTranslationMatrix<float>({pos.xy, -g_kDefaultCameraPos.z});
    m_camFrustum.SetMatrix(m_matProj * m_matView);
}

inline void OrthoCamera::SetCameraUpdateFunction(std::function<void(OrthoCamera*)>&& f)
{
    m_camUpdateFunc = std::move(f);
}

inline void Window::SetPixelMode(const PixelMode& mode)
{
    if(pixelMode != mode)
        pixelMode = mode;
}

inline const PixelMode& Window::GetPixelMode() const
{
    return pixelMode;
}

inline void Window::SetPostProcessMode(const PostProcMode& mode)
{
    if(m_postProcMode != mode)
        m_postProcMode = mode;
}

const PostProcMode& Window::GetPostProcessMode() const
{
    return m_postProcMode;
}

void Window::Start(std::int32_t width, std::int32_t height, const char* name)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_COMPAT_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    m_windowHandle = glfwCreateWindow(width, height, name, nullptr, nullptr);
    glfwMakeContextCurrent(m_windowHandle);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return;
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    EnableDepth(true);
    CreateLayer(width, height);
    SetCurrentLayer(0);
    m_viewport = {ivec2::Zero(), {width, height}};
    vecPerspCameras.emplace_back(this);
    vecOrthoCameras.emplace_back(this);
    m_depthBuffer.resize(width * height, 0);
    vecPerspCameras[0].SetCameraUpdateMode(PerspCamera::Mode::FirstPerson);
    shaderManager.AddShader(Shader(
        CompileProgram({
            CompileShader(GL_VERTEX_SHADER, ReadShader("res/shaders/default.vert").c_str()),
            CompileShader(GL_FRAGMENT_SHADER, ReadShader("res/shaders/default.frag").c_str())
        })
    ));
    shaderManager.AddShader(Shader(
        CompileProgram({
            CompileShader(GL_VERTEX_SHADER, ReadShader("res/shaders/sprite_batch.vert").c_str()),
            CompileShader(GL_FRAGMENT_SHADER, ReadShader("res/shaders/sprite_batch.frag").c_str())
        }),
        [&](Shader& instance)
        {
            for(std::uint32_t i = 0u; i < g_kSpriteBatchMaxSprites; i++)
                instance.SetUniform("u_buffers[" + std::to_string(i) + "]", &i);
        }
    ));
    shaderManager.AddShader(Shader(
        CompileProgram({
            CompileShader(GL_VERTEX_SHADER, ReadShader("res/shaders/geo_batch.vert").c_str()),
            CompileShader(GL_FRAGMENT_SHADER, ReadShader("res/shaders/geo_batch.frag").c_str())
        })
    ));
    shaderManager.AddShader(Shader(
        CompileProgram({
            CompileShader(GL_VERTEX_SHADER, ReadShader("res/shaders/lighting.vert").c_str()),
            CompileShader(GL_FRAGMENT_SHADER, ReadShader("res/shaders/lighting.frag").c_str())
        }),
        [&](Shader& instance)
        {
            for(std::int32_t i = 0; i < g_kPointLightCount; i++)
                m_arrPointLights[i].Set(instance, "u_pointLights[" + std::to_string(i) + "]");
            for(std::int32_t i = 0; i < g_kDirLightCount; i++)
                m_arrDirLights[i].Set(instance, "u_dirLights[" + std::to_string(i) + "]");
            for(std::int32_t i = 0; i < g_kSpotLightCount; i++)
                m_arrSpotLights[i].Set(instance, "u_spotLights[" + std::to_string(i) + "]");
        },
        [&](Shader& instance)
        {
            instance.SetUniform("u_camMatrix", GetPerspCam().GetFrustum().GetMatrix());
            instance.SetUniform("u_camPos", GetPerspCam().pos);
        }
    ));
    shaderManager.AddShader(Shader(
        CompileProgram({
            CompileShader(GL_VERTEX_SHADER, ReadShader("res/shaders/post_processing.vert").c_str()),
            CompileShader(GL_FRAGMENT_SHADER, ReadShader("res/shaders/post_processing.frag").c_str())
        }),
        [&](Shader& instance)
        {
            instance.SetUniform("u_scrQuad", 0);
            instance.SetUniform("u_postProcMode", (int)m_postProcMode);
            BindTexture(m_vecFramebuffers[0].renderTargets[0], 0);
        }
    ));
    shaderManager.AddShader({
        CompileProgram({
            CompileShader(GL_VERTEX_SHADER, ReadShader("res/shaders/cubemap.vert").c_str()),
            CompileShader(GL_GEOMETRY_SHADER, ReadShader("res/shaders/cubemap.geom").c_str()),
            CompileShader(GL_FRAGMENT_SHADER, ReadShader("res/shaders/cubemap.frag").c_str())
        }),
        [&](Shader& instance)
        {
            instance.SetUniform("u_projection", GetPerspCam().GetProjMatrix());
            instance.SetUniform("u_view", mat4(mat3(GetPerspCam().GetViewMatrix())));
            if(m_skyboxCubeMap)
                glBindTexture(GL_TEXTURE_CUBE_MAP, m_skyboxCubeMap);
        }
    });
    SetShader(0);
    constexpr std::array<default_vertex, 4> vertices = 
    {
        default_vertex{{-1.0f,  1.0f, -0.9219219f, 1.0f}, {0.0f, 0.0f}},
        default_vertex{{-1.0f, -1.0f, -0.9219219f, 1.0f}, {0.0f, 1.0f}},
        default_vertex{{ 1.0f,  1.0f, -0.9219219f, 1.0f}, {1.0f, 0.0f}},
        default_vertex{{ 1.0f, -1.0f, -0.9219219f, 1.0f}, {1.0f, 1.0f}}
    };
    m_quadVAO.Build();
    m_quadVBO.Build(vertices);
    m_quadVBO.AddAttrib(0, 4, offsetof(default_vertex, position));
    m_quadVBO.AddAttrib(1, 2, offsetof(default_vertex, texcoord));
    m_skyboxVAO.Build();
    CreateFBO(GL_COLOR_ATTACHMENT0);
    UserStart();
    while(!glfwWindowShouldClose(m_windowHandle))
    {
        Begin();
        BindFBO(0);
        UserUpdate();
        DrawLayers();
        UnbindFBO();
        m_quadVAO.Bind();
        SetShader(4);
        EnableDepth(false);
        Clear(vec4::Zero());
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        m_quadVAO.Unbind();
        EnableDepth(true);
        End();
    }
}

inline float Window::GetDeltaTime() const
{
    return timer.GetDeltaTime();
}

inline float Window::GetAspectRatio() const
{
    return m_vecDrawTargets[m_drawTarget].GetAspectRatio();
}

inline void Window::SetShader(const MapKey& key)
{
    shaderManager.SetShader(key);
}

inline GLFWwindow* Window::GetHandle()
{
    return m_windowHandle;
}

inline Shader* Window::GetActiveShader()
{
    return shaderManager.GetActiveShader();
}

inline void Window::SetPerspCam(const std::size_t& index)
{
    if(activePerspCamera != index && index < vecPerspCameras.size())
        activePerspCamera = index;
}

inline void Window::SetOrthoCam(const std::size_t& index)
{
    if(activeOrthoCamera != index && index < vecOrthoCameras.size())
        activeOrthoCamera = index;
}

inline PerspCamera& Window::GetPerspCam()
{
    return vecPerspCameras[activePerspCamera];
}

inline OrthoCamera& Window::GetOrthoCam()
{
    return vecOrthoCameras[activeOrthoCamera];
}

inline Frustum<float>& Window::GetActiveFrustum(const Pass& p)
{
    if(p == Pass::Pass2D)
        return vecOrthoCameras[activeOrthoCamera].GetFrustum();
    else
        return vecPerspCameras[activePerspCamera].GetFrustum();
}

inline Key Window::GetKey(int key)
{
    const int s = glfwGetKey(m_windowHandle, key);
    if(!m_mapKeyboardInput.count(key))
        return (m_mapKeyboardInput[key] = s == GLFW_PRESS ? Key::Pressed : Key::None);
    bool pressed = (m_mapKeyboardInput.at(key) == Key::Pressed || m_mapKeyboardInput.at(key) == Key::Held);
    if(s == GLFW_PRESS)
        m_mapKeyboardInput[key] = pressed ? Key::Held : Key::Pressed;
    else
        m_mapKeyboardInput[key] = pressed ? Key::Released : Key::None;
    return m_mapKeyboardInput[key];
}

inline Key Window::GetMouseButton(int button)
{
    const int s = glfwGetMouseButton(m_windowHandle, button);
    if(!m_mapMouseInput.count(button)) 
        return (m_mapMouseInput[button] = s == GLFW_PRESS ? Key::Pressed : Key::None);
    bool pressed = (m_mapMouseInput.at(button) == Key::Pressed || m_mapMouseInput.at(button) == Key::Held);
    if(s == GLFW_PRESS)
        m_mapMouseInput[button] = pressed ? Key::Held : Key::Pressed;
    else
        m_mapMouseInput[button] = pressed ? Key::Released : Key::None;
    return m_mapMouseInput[button];
}

inline void Window::Clear(const vec4& c)
{
    int code = GL_COLOR_BUFFER_BIT;
    if(m_depthEnabled) code |= GL_DEPTH_BUFFER_BIT;
    if(m_stencilEnabled) code |= GL_STENCIL_BUFFER_BIT;
    glClearColor(c.r, c.g, c.b, c.a);
    glClear(code);
    std::memset(m_depthBuffer.data(), 0, sizeof(float) * GetWidth() * GetHeight());
    m_vecDrawTargets[m_drawTarget].Clear(0);
}

inline void Window::CreateFBO(const GLenum& attachment)
{
    m_vecFramebuffers.emplace_back(attachment, GetWidth(), GetHeight());
}

inline void Window::CreateFBO(const std::vector<GLenum>& attachments)
{
    m_vecFramebuffers.emplace_back(attachments, GetWidth(), GetHeight());
}

inline void Window::BindFBO(const std::size_t& index)
{
    if(index < m_vecFramebuffers.size())
        m_vecFramebuffers[index].Bind();
}

inline void Window::UnbindFBO()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

inline void Window::EnableDepth(bool enable)
{
    if((m_depthEnabled = enable))
        glEnable(GL_DEPTH_TEST);
    else
        glDisable(GL_DEPTH_TEST);
}

inline void Window::EnableStencil(bool enable)
{
    if((m_stencilEnabled = enable))
        glEnable(GL_STENCIL_TEST);
    else
        glDisable(GL_STENCIL_TEST);
}

inline void Window::Begin()
{
    timer.Update();
    for(auto& cam : vecPerspCameras) cam.Update();
    for(auto& cam : vecOrthoCameras) cam.Update();
    shaderManager.UpdateShader();
}

inline void Window::DrawLayers()
{
    SetShader(0);
    m_quadVAO.Bind();
    for(auto& drawTarget : m_vecDrawTargets)
    {
        UpdateTexture(
            drawTarget.GetId(),
            drawTarget.GetWidth(),
            drawTarget.GetHeight(),
            drawTarget.GetPixelData()
        );
        BindTexture(drawTarget.GetId());
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
    BindTexture(0);
    m_quadVAO.Unbind();
}

inline void Window::End()
{
    glfwSwapBuffers(m_windowHandle);
    glfwPollEvents();
}

inline void Window::CreateLayer(std::int32_t width, std::int32_t height)
{
    if(width <= 0 || height <= 0) {width = GetWidth(); height = GetHeight();}
    m_vecDrawTargets.emplace_back(width, height);
}

inline void Window::SetCurrentLayer(const std::size_t& index)
{
    if(m_drawTarget != index && index < m_vecDrawTargets.size())
        m_drawTarget = index;
}

inline Layer& Window::GetLayer(const std::size_t& index)
{
    return m_vecDrawTargets[index];
}

inline const std::int32_t& Window::GetWidth() const
{
    return m_vecDrawTargets[m_drawTarget].GetWidth();
}

inline const std::int32_t& Window::GetHeight() const
{
    return m_vecDrawTargets[m_drawTarget].GetHeight();
}

inline const Color& Window::GetPixel(std::int32_t x, std::int32_t y) const
{
    return m_vecDrawTargets[m_drawTarget].GetPixel(x, y);
}

inline void Window::SetSampleMode(const Sprite::SampleMode& s)
{
    m_vecDrawTargets[m_drawTarget].SetSampleMode(s);
}

inline const Sprite::SampleMode& Window::GetSampleMode() const
{
    return m_vecDrawTargets[m_drawTarget].GetSampleMode();
}

inline const dvec2 Window::GetMousePos() const
{
    dvec2 res;
    glfwGetCursorPos(m_windowHandle, &res.x, &res.y);
    return res;
}

inline const ivec2 Window::GetScreenSize() const
{
    return m_vecDrawTargets[m_drawTarget].GetSize();
}

inline const Rect<std::int32_t>& Window::GetViewport() const
{
    return m_viewport;
}

inline void Window::SetPixel(std::int32_t x, std::int32_t y, const Color& color)
{
    Layer& layer = m_vecDrawTargets[m_drawTarget];
    auto setPixel = [this, &layer, x, y, color]() -> void
    {
        if(!layer.IsCameraEnabled()) return layer.SetPixel(x, y, color);
        vec4 pos = {x, y, 0.0f, 1.0f};
        const vec2 scrSize = this->GetScreenSize();
        pos.xy = ScreenToWorldPos(pos.xy, scrSize);
        pos = this->GetOrthoCam().GetFrustum().GetMatrix() * pos;
        pos.xy = WorldToScreenPos(pos.xy / (pos.w != 0.0f ? pos.w : 1.0f), scrSize);
        layer.SetPixel(pos.x, pos.y, color);
    };
    switch(pixelMode)
    {
        case PixelMode::Mask:
            if(color.a == 255)
                setPixel();
        break;
        case PixelMode::Alpha:
            if(color.a != 0)
                setPixel();
        break;
        case PixelMode::Normal:
            setPixel();
        break;
        case PixelMode::Custom:
            if(m_funcDrawPixel && m_funcDrawPixel(x,y,color))
                setPixel();
        break;
    }
}

inline void Window::SetAntiAliasedPixel(std::int32_t x, std::int32_t y, const Color& color)
{
    const Color c = {color.rgb, (std::uint8_t)(255 - color.a)};
    if(GetPixel(x, y).a <= c.a)
        SetPixel(x, y, c);
}

inline bool Window::ClipLine(std::int32_t& sx, std::int32_t& sy, std::int32_t& ex, std::int32_t& ey)
{
    static constexpr int regInside = 0, regLeft = 1, regRight = 2, regBottom = 4, regTop = 8;
    const std::int32_t w = GetWidth();
    const std::int32_t h = GetHeight();
    auto regCode = [&](std::int32_t x, std::int32_t y) -> int
    {
        int res = regInside;
        if(x < 0) res |= regLeft; else if(x > w) res |= regRight;
        if(y < 0) res |= regBottom; else if(y > h) res |= regTop;
        return res;
    };
    int sc = regCode(sx, sy);
    int ec = regCode(ex, ey);
    while(true)
    {
        if(!(sc | ec)) return true;
        else if(ec & sc) return false;
        else
        {
            int code = sc ? sc : ec;
            int x = 0, y = 0;
            if(code & regTop) {x = sx + (ex - sx) * (h - sy) / (ey - sy); y = h;}
            else if(code & regBottom) {x = sx + (sx - ex) * (sy) / (ey - sy); y = 0;}
            else if(code & regRight) {y = sy + (ey - sy) * (w - sx) / (ex - sx); x = w;}
            else if(code & regLeft) {y = sy + (sy - ey) * (sx) / (ex - sx); x = 0;}
            if(code == sc) {sx = x; sy = y; sc = regCode(sx, sy);}
            else {ex = x; ey = y; ec = regCode(ex, ey);}
        }
    }
    return true;
}

int Window::ClipTriangle(const Plane<float>& plane, Triangle& in, Triangle& out0, Triangle& out1)
{
    vec4 insidePos[3], insideCol[3]; 
    vec3 insideNorm[3], insideTex[3];
    vec4 outsidePos[3], outsideCol[3]; 
    vec3 outsideNorm[3], outsideTex[3];
    int insideCount = 0, outsideCount = 0;
    if(plane.Intersects(in.pos[0]) != Intersection::BACK)
    {
        insidePos[insideCount] = in.pos[0];
        insideNorm[insideCount] = in.norm[0];
        insideTex[insideCount] = in.tex[0];
        insideCol[insideCount] = in.col[0];
        ++insideCount;
    }
    else
    {
        outsidePos[outsideCount] = in.pos[0];
        outsideNorm[outsideCount] = in.norm[0];
        outsideTex[outsideCount] = in.tex[0];
        outsideCol[outsideCount] = in.col[0];
        ++outsideCount;
    }
    if(plane.Intersects(in.pos[1]) != Intersection::BACK)
    {
        insidePos[insideCount] = in.pos[1];
        insideNorm[insideCount] = in.norm[1];
        insideTex[insideCount] = in.tex[1];
        insideCol[insideCount] = in.col[1];
        ++insideCount;
    }
    else
    {
        outsidePos[outsideCount] = in.pos[1];
        outsideNorm[outsideCount] = in.norm[1];
        outsideTex[outsideCount] = in.tex[1];
        outsideCol[outsideCount] = in.col[1];
        ++outsideCount;
    }
    if(plane.Intersects(in.pos[2]) != Intersection::BACK)
    {
        insidePos[insideCount] = in.pos[2];
        insideNorm[insideCount] = in.norm[2];
        insideTex[insideCount] = in.tex[2];
        insideCol[insideCount] = in.col[2];
        ++insideCount;
    }
    else
    {
        outsidePos[outsideCount] = in.pos[2];
        outsideNorm[outsideCount] = in.norm[2];
        outsideTex[outsideCount] = in.tex[2];
        outsideCol[outsideCount] = in.col[2];
        ++outsideCount;
    }
    if(insideCount == 0)
        return 0;
    if(insideCount == 3)
    {
        out0 = in;
        return 1;
    }
    if(insideCount == 1 && outsideCount == 2)
    {
    	float t;
    	out0.pos[0] = insidePos[0];
        out0.norm[0] = insideNorm[0];
        out0.tex[0] = insideTex[0];
        out0.col[0] = insideCol[0];
    	out0.pos[1].xyz = plane.IntersectionPoint(insidePos[0].xyz, outsidePos[0].xyz, t);
        out0.pos[1].w = Lerp(insidePos[0].w, outsidePos[0].w, t);
        out0.norm[1] = Lerp(insideNorm[0], outsideNorm[0], t);
        out0.tex[1] = Lerp(insideTex[0], outsideTex[0], t);
        out0.col[1] = Lerp(insideCol[0], outsideCol[0], t);
    	out0.pos[2].xyz = plane.IntersectionPoint(insidePos[0].xyz, outsidePos[1].xyz, t);
        out0.pos[2].w = Lerp(insidePos[0].w, outsidePos[1].w, t);
        out0.norm[2] = Lerp(insideNorm[0], outsideNorm[1], t);
        out0.tex[2] = Lerp(insideTex[0], outsideTex[1], t);
        out0.col[2] = Lerp(insideCol[0], outsideCol[1], t);
        return 1;
    }
    if(insideCount == 2 && outsideCount == 1)
    {
    	float t;
        out0.pos[0] = insidePos[0];
        out0.norm[0] = insideNorm[0];
        out0.tex[0] = insideTex[0];
        out0.col[0] = insideCol[0];
        out1.pos[0] = out0.pos[1] = insidePos[1];
        out1.norm[0] = out0.norm[1] = insideNorm[1];
        out1.tex[0] = out0.tex[1] = insideTex[1];
        out1.col[0] = out0.col[1] = insideCol[1];
    	out1.pos[1].xyz = out0.pos[2].xyz = plane.IntersectionPoint(insidePos[0].xyz, outsidePos[0].xyz, t);
        out1.pos[1].w = out0.pos[2].w = Lerp(insidePos[0].w, outsidePos[0].w, t);
    	out1.norm[1] = out0.norm[2] = Lerp(insideNorm[0], outsideNorm[0], t);
        out1.tex[1] = out0.tex[2] = Lerp(insideTex[0], outsideTex[0], t);
        out1.col[1] = out0.col[2] = Lerp(insideCol[0], outsideCol[0], t);
        out1.pos[2].xyz = plane.IntersectionPoint(insidePos[1].xyz, outsidePos[0].xyz, t);
        out1.pos[2].w = Lerp(insidePos[1].w, outsidePos[0].w, t);
        out1.norm[2] = Lerp(insideNorm[1], outsideNorm[0], t);
        out1.tex[2] = Lerp(insideTex[1], outsideTex[0], t);
        out1.col[2] = Lerp(insideCol[1], outsideCol[0], t);
    	return 2;
    }
    return 0;
}

void Window::RasterizeTriangle(const Sprite& sprite, const Triangle& triangle, const mat4& world)
{
    std::list<Triangle> listTriangles;
    const vec2 scrSize = GetScreenSize();
    Triangle temp = triangle;
    temp.pos[0].w = temp.pos[1].w = temp.pos[2].w = 1.0f;
    temp.tex[0].z = temp.tex[1].z = temp.tex[2].z = 1.0f;
    temp.pos[0] = world * temp.pos[0];
    temp.pos[1] = world * temp.pos[1];
    temp.pos[2] = world * temp.pos[2];
    const mat3 inv = mat3(world.Inverse().Transpose());
    temp.norm[0] = inv * temp.norm[0];
    temp.norm[1] = inv * temp.norm[1];
    temp.norm[2] = inv * temp.norm[2];
    PerspCamera& cam = vecPerspCameras[activePerspCamera];
    Triangle clipped[2];
    listTriangles.push_back(temp);
    int newTris = 1;
    for(int i = 0; i < 6; i++)
    {
    	int trisToAdd = 0;
    	while(newTris > 0)
    	{
            Triangle test = listTriangles.front();
    		listTriangles.pop_front();
    		newTris--;
    		switch (i)
    		{
                case 0: trisToAdd = ClipTriangle(cam.GetFrustum().near, test, clipped[0], clipped[1]); break;
                case 1: trisToAdd = ClipTriangle(cam.GetFrustum().far, test, clipped[0], clipped[1]); break;
                case 2:	trisToAdd = ClipTriangle(cam.GetFrustum().top, test, clipped[0], clipped[1]); break;
                case 3:	trisToAdd = ClipTriangle(cam.GetFrustum().bottom, test, clipped[0], clipped[1]); break;
                case 4:	trisToAdd = ClipTriangle(cam.GetFrustum().right, test, clipped[0], clipped[1]); break;
                case 5:	trisToAdd = ClipTriangle(cam.GetFrustum().left, test, clipped[0], clipped[1]); break;
            }
            for(int j = 0; j < trisToAdd; j++)
            	listTriangles.push_back(clipped[j]);
    	}
        newTris = listTriangles.size();
    }
    for(auto &tri : listTriangles)
    {
        tri.pos[0] = cam.GetFrustum().GetMatrix() * tri.pos[0];
        tri.pos[1] = cam.GetFrustum().GetMatrix() * tri.pos[1];
        tri.pos[2] = cam.GetFrustum().GetMatrix() * tri.pos[2];
        tri.pos[0].xyz /= tri.pos[0].w;
        tri.pos[1].xyz /= tri.pos[1].w;
        tri.pos[2].xyz /= tri.pos[2].w;
        tri.tex[0] /= tri.pos[0].w;
        tri.tex[1] /= tri.pos[1].w;
        tri.tex[2] /= tri.pos[2].w;
        tri.norm[0] /= tri.pos[0].w;
        tri.norm[1] /= tri.pos[1].w;
        tri.norm[2] /= tri.pos[2].w;
        tri.pos[0].xy = WorldToScreenPos(tri.pos[0].xy, scrSize);
        tri.pos[1].xy = WorldToScreenPos(tri.pos[1].xy, scrSize);
        tri.pos[2].xy = WorldToScreenPos(tri.pos[2].xy, scrSize);
        DrawTexturedTriangle(sprite,
            tri.pos[0].xy, tri.norm[0], tri.tex[0], tri.col[0],
            tri.pos[1].xy, tri.norm[1], tri.tex[1], tri.col[1],
            tri.pos[2].xy, tri.norm[2], tri.tex[2], tri.col[2]);
    }
}

void Window::DrawLine(std::int32_t sx, std::int32_t sy, std::int32_t ex, std::int32_t ey, const Color& color, float width)
{
    if(!ClipLine(sx, sy, ex, ey) || width <= 0.0f) return;
    std::int32_t dx = abs(ex - sx), px = sx < ex ? 1 : -1;
    std::int32_t dy = abs(ey - sy), py = sy < ey ? 1 : -1;
    std::int32_t err;
    float e = hypot<float>(dx, dy);
    width = 255 * (width - 1);
    dx *= 255 / e;
    dy *= 255 / e;
    if(dx < dy)
    {
        ex = round((e + width * 0.5f) / dy);
        err = ex * dy - width * 0.5f;
        for(sx -= ex * px; ; sy += py)
        {
            SetAntiAliasedPixel(ex = sx, sy, {color.rgb, (std::uint8_t)err});
            for(e = dy - err - width; e + dy < 255; e += dy)  
                SetPixel(ex += px, sy, color);
            SetAntiAliasedPixel(ex + px, sy, {color.rgb, (std::uint8_t)e});
            if(sy == ey) break;
            err += dx;
            if(err > 255)
            {
                err -= dy;
                sx += px;
            }
        }
    }
    else
    {
        ey = round((e + width * 0.5f) / dx);
        err = ey * dx - width * 0.5f;
        for(sy -= ey * py; ; sx += px)
        {
            SetAntiAliasedPixel(sx, ey = sy, {color.rgb, (std::uint8_t)err});
            for(e = dx - err - width; e + dx < 255; e += dx)
                SetPixel(sx, ey += py, color);
            SetAntiAliasedPixel(sx, ey + py, {color.rgb, (std::uint8_t)e});
            if(sx == ex) break;
            err += dy;
            if(err > 255)
            {
                err -= dx;
                sy += py;
            }
        } 
    }
}

inline void Window::DrawRect(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, const Color& color)
{
    w = Clamp(w, 0, GetWidth());
    h = Clamp(h, 0, GetHeight());
    for(std::int32_t i = x; i <= x + w; i++)
        for(std::int32_t j = y; j <= y + h; j++)
            SetPixel(i, j, color);
}

inline void Window::DrawRectOutline(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, const Color& color, float angle, float width, float ox, float oy)
{
    if(NotRotated(angle))
    {
        DrawLine(x, y, x, y + h, color, width);
        DrawLine(x, y, x + w, y, color, width);
        DrawLine(x + w, y + h, x, y + h, color, width);
        DrawLine(x + w, y + h, x + w, y, color, width);
        return;
    }
    const vec2 pos0 = Rotate<float>(angle, 0, h, ox, oy);
    const vec2 pos1 = Rotate<float>(angle, w, 0, ox, oy);
    const vec2 pos2 = Rotate<float>(angle, w, h, ox, oy);
    DrawLine(x + pos2.x, y + pos2.y, x + pos1.x, y + pos1.y, color, width);
    DrawLine(x + pos2.x, y + pos2.y, x + pos0.x, y + pos0.y, color, width);
    DrawLine(x, y, x + pos1.x, y + pos1.y, color, width);
    DrawLine(x + pos0.x, y + pos0.y, x, y, color, width);
}

inline void Window::DrawCircle(std::int32_t cx, std::int32_t cy, std::int32_t radius, const Color& color)
{
    if(cx + radius > GetWidth() && cx - radius < 0 && cy + radius > GetHeight() && cy - radius < 0) return DrawRect(0, 0, GetWidth(), GetHeight(), color);
    auto drawLine = [this, color](std::int32_t sx, std::int32_t ex, std::int32_t y)
    {
    	for(std::int32_t x = sx; x <= ex; x++) SetPixel(x, y, color);
    };
    std::int32_t x = radius;
    std::int32_t y = 0;
    std::int32_t dx = 1 - radius * 2;
    std::int32_t dy = 0;
    std::int32_t err = 0;
    while(x >= y)
    {
        drawLine(cx - x, cx + x, cy + y);
        drawLine(cx - x, cx + x, cy - y);
        drawLine(cx - y, cx + y, cy + x);
        drawLine(cx - y, cx + y, cy - x);
        y++;
        err += dy;
        dy += 2;
        if(err * 2 + dx > 0)
        {
            x--;
            err += dx;
            dx += 2;
        }
    }
}

inline void Window::DrawCircleOutline(std::int32_t cx, std::int32_t cy, std::int32_t radius, const Color& color)
{
    if(radius < 0 || cx - radius > GetWidth() || cx + radius < 0 || cy - radius > GetHeight() || cy + radius < 0) return;
    auto drawPixels = [&](std::int32_t x, std::int32_t y)
    {
        SetPixel(cx + x, cy + y, color); 
        SetPixel(cx - x, cy + y, color); 
        SetPixel(cx + x, cy - y, color); 
        SetPixel(cx - x, cy - y, color); 
        SetPixel(cx + y, cy + x, color); 
        SetPixel(cx - y, cy + x, color); 
        SetPixel(cx + y, cy - x, color); 
        SetPixel(cx - y, cy - x, color); 
    };
    std::int32_t x = 0;
    std::int32_t y = radius;
    std::int32_t d1 = 1 - radius;
    std::int32_t c1 = 3;
    std::int32_t c2 = 5 - 2 * radius;
    drawPixels(x, y);
    while(x < y)
    {
        if(d1 < 0)
        {
            d1 += c1;
            c2 += 2;
        }
        else
        {
            d1 += c2;
            c2 += 4;
            y--;
        }
        c1 += 2;
        drawPixels(++x, y);
    }
}

void Window::DrawEllipse(std::int32_t xe, std::int32_t ye, std::int32_t rx, std::int32_t ry, const Color& color)
{
    if(xe + rx > GetWidth() && xe - rx < 0 && ye + ry > GetHeight() && ye - ry < 0) return DrawRect(0, 0, GetWidth(), GetHeight(), color);
    if(rx == ry) return DrawCircle(xe, ye, rx, color);
    auto drawLine = [this, color](std::int32_t sx, std::int32_t ex, std::int32_t y)
    {
        for(std::int32_t x = sx; x <= ex; x++) SetPixel(x, y, color);
    };
    float x = 0.0f;
    float y = ry;
    const float sry = ry * ry;
    const float srx = rx * rx;
    float p1 = sry - srx * ry + srx * 0.25f;
    float dx = 0.0f;
    float dy = 2 * y * srx;
    while(dx < dy)
    {
        drawLine(xe - x, xe + x, ye + y);
        drawLine(xe - x, xe + x, ye - y);
        if(p1 < 0.0f)
        {
            x++;
            dx += 2 * sry;
            p1 += dx + sry;
        }
        else
        {
            x++;
            y--;
            dx += 2 * sry;
            dy -= 2 * srx;
            p1 += dx - dy + sry;
        }
    }
    float p2 = sry * (x + 0.5f) * (x + 0.5f) + srx * (y - 1.0f) * (y - 1.0f) - srx * sry;
    while(y >= 0.0f)
    {
        drawLine(xe - x, xe + x, ye + y);
        drawLine(xe - x, xe + x, ye - y);
        if(p2 > 0.0f)
        {
            y--;
            dy -= 2 * srx;
            p2 += srx - dy;
        }
        else
        {
            x++;
            y--;
            dy -= 2 * srx;
            dx += 2 * sry;
            p2 += dx - dy + srx;
        }
    }
}

void Window::DrawEllipseOutline(std::int32_t xe, std::int32_t ye, std::int32_t rx, std::int32_t ry, const Color& color)
{
    if(rx < 0 || xe - rx > GetWidth() || xe + rx < 0 || ye - ry > GetHeight() || ye + ry < 0) return;
    if(rx == ry) return DrawCircleOutline(xe, ye, rx, color);
    auto setPixels = [this, color, xe, ye](std::int32_t x, std::int32_t y)
    {
        SetPixel(xe - x, ye - y, color);
        SetPixel(xe + x, ye - y, color);
        SetPixel(xe - x, ye + y, color);
        SetPixel(xe + x, ye + y, color);
    };
    float x = 0.0f;
    float y = ry;
    const float sry = ry * ry;
    const float srx = rx * rx;
    float p1 = sry - srx * ry + srx * 0.25f;
    float dx = 0.0f;
    float dy = 2 * y * srx;
    while(dx < dy)
    {
        setPixels(x, y);
        if(p1 < 0.0f)
        {
            x++;
            dx += 2 * sry;
            p1 += dx + sry;
        }
        else
        {
            x++;
            y--;
            dx += 2 * sry;
            dy -= 2 * srx;
            p1 += dx - dy + sry;
        }
    }
    float p2 = sry * (x + 0.5f) * (x + 0.5f) + srx * (y - 1.0f) * (y - 1.0f) - srx * sry;
    while(y >= 0.0f)
    {
        setPixels(x, y);
        if(p2 > 0.0f)
        {
            y--;
            dy -= 2 * srx;
            p2 += srx - dy;
        }
        else
        {
            x++;
            y--;
            dy -= 2 * srx;
            dx += 2 * sry;
            p2 += dx - dy + srx;
        }
    }
}

void Window::DrawRoundedRect(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, std::int32_t rx, std::int32_t ry, const Color& color)
{
    //TODO
    return;
}

void Window::DrawRoundedRectOutline(std::int32_t xe, std::int32_t ye, std::int32_t w, std::int32_t h, std::int32_t rx, std::int32_t ry, const Color& color, float width)
{
    //TODO
    return;
}

void Window::DrawQuadBezierSegment(std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, const Color& color, float width)
{
    DrawQuadRationalBezierSegment(x0, y0, x1, y1, x2, y2, color, 1.0f, width);
}

void Window::DrawQuadBezierCurve(std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, const Color& color, float width)
{
    DrawQuadRationalBezierCurve(x0, y0, x1, y1, x2, y2, color, 1.0f, width);
}

void Window::DrawQuadRationalBezierSegment(std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, const Color& color, float weight, float width)
{
    std::int32_t sx = x2 - x1, sy = y2 - y1;
    std::int32_t dx = x0 - x2, dy = y0 - y2, xx = x0 - x1, yy = y0 - y1;
    float xy = xx * sy + yy * sx, curr = xx * sy - yy * sx, err = 0.0f, e = 0.0f, ed = 0.0f;
    bool stop = false;
    if(curr == 0.0f || weight <= 0.0f) return;
    if(sx * sx + sy * sy > xx * xx + yy * yy)
    {
        x2 = x0;
        x0 -= dx;
        y2 = y0;
        y0 -= dy;
        curr *= -1;
    }
    xx = 2.0f * (4.0f * weight * sx * xx + dx * dx);
    yy = 2.0f * (4.0f * weight * sy * yy + dy * dy);
    sx = x0 < x2 ? 1 : -1;
    sy = y0 < y2 ? 1 : -1;
    xy = -2.0f * sx * sy * (2.0f * weight * xy + dx * dy);
    if(curr * sx * sy < 0)
    {
        xx *= -1;
        yy *= -1;
        xy *= -1;
        curr *= -1;
    }
    dx = 4.0f * weight * (x1 - x0) * sy * curr + xx * 0.5f;
    dy = 4.0f * weight * (y0 - y1) * sx * curr + yy * 0.5f;
    if(weight < 0.5f && (dx + xx <= 0 || dy + yy >= 0))
    {
        curr = (weight + 1.0f) * 0.5f;
        weight = sqrt(weight);
        xy = 1.0f / (weight + 1.0f);
        sx = round((x0 + 2.0f * weight * x1 + x2) * xy * 0.5f);
        sy = round((y0 + 2.0f * weight * y1 + y2) * xy * 0.5f);
        dx = round((weight * x1 + x0) * xy);
        dy = round((y1 * weight + y0) * xy);
        DrawQuadRationalBezierSegment(x0, y0, dx, dy, sx, sy, color, curr, width);
        dx = round((weight * x1 + x2) * xy);
        dy = round((y1 * weight + y2) * xy);
        return DrawQuadRationalBezierSegment(sx, sy, dx, dy, x2, y2, color, curr, width);
    }
    for(err = 0; dy + 2 * yy < 0 && dx + 2 * xx > 0;)
        if(dx + dy + xy < 0)
        {
            do
            {
                ed = -dy - 2 * dy * dx * dx / (4.0f * dy * dy + dx * dx);
                weight = (width - 1) * ed;
                x1 = floor((err - ed - weight * 0.5f) / dy);
                e = err - x1 * dy - weight * 0.5f;
                x1 = x0 - x1 * sx;
                SetAntiAliasedPixel(x1, y0, {color.rgb, (std::uint8_t)(255 * e / ed)});
                for(e = -weight - dy - e; e - dy < ed; e -= dy)
                    SetPixel(x1 += sx, y0, color);
                SetAntiAliasedPixel(x1 + sx, y0, {color.rgb, (std::uint8_t)(255 * e / ed)});
                if(y0 == y2) return;
                y0 += sy;
                dy += xy;
                err += dx;
                dx += xx;
                if(2 * err + dy > 0)
                {
                    x0 += sx;
                    dx += xy;
                    err += dy;
                    dy += yy;
                }
                if(x0 != x2 && (dx + 2 * xx <= 0 || dy + 2 * yy >= 0))
                {
                    if(abs(y2 - y0) > abs(x2 - x0))
                    {
                        stop = true;
                        break;
                    }
                    else
                        break;
                }
            } while(dx + dy + xy < 0);
            if(stop) break;
            for(curr = err - dy - weight * 0.5f, y1 = y0; curr < ed; y1 += sy, curr += dx)
            {
                for(e = curr, x1 = x0; e - dy < ed; e -= dy)
                    SetPixel(x1 -= sx, y1, color);
                SetAntiAliasedPixel(x1 - sx, y1, {color.rgb, (std::uint8_t)(255 * e / ed)});
            }
        }
        else
        {
            do
            {
                ed = dx + 2 * dx * dy * dy / (4.0f * dx * dx + dy * dy);
                weight = (width - 1) * ed;
                y1 = floor((err + ed + weight * 0.5f) / dx);
                e = y1 * dx - weight * 0.5f - err;
                y1 = y0 - y1 * sy;
                SetAntiAliasedPixel(x0, y1, {color.rgb, (std::uint8_t)(255 * e / ed)});
                for(e = dx - e - weight; e + dx < ed; e += dx)
                    SetPixel(x0, y1 += sy, color);
                SetAntiAliasedPixel(x0, y1 + sy, {color.rgb, (std::uint8_t)(255 * e / ed)});
                if(x0 == x2) return;
                x0 += sx;
                dx += xy;
                err += dy;
                dy += yy;
                if(2 * err + dx < 0)
                {
                    y0 += sy;
                    dy += xy;
                    err += dx;
                    dx += xx;
                }
                if(y0 != y2 && (dx + 2 * xx <= 0 || dy + 2 * yy >= 0))
                {
                    if(abs(y2 - y0) <= abs(x2 - x0))
                    {
                        stop = true;
                        break;
                    }
                    else
                        break;
                }
            } while(dx + dy + xy >= 0);
            if(stop) break;
            for(curr = -err + dx - weight * 0.5f, x1 = x0; curr < ed; x1 += sx, curr -= dy)
            {
                for(e = curr, y1 = y0; e + dx < ed; e += dx)
                    SetPixel(x1, y1 -= sy, color);
                SetAntiAliasedPixel(x1, y1 - sy, {color.rgb, (std::uint8_t)(255 * e / ed)});
            }
        }
    DrawLine(x0, y0, x2, y2, color, width);
}

void Window::DrawQuadRationalBezierCurve(std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, const Color& color, float weight, float width)
{
    std::int32_t x = x0 - 2 * x1 + x2, y = y0 - 2 * y1 + y2;
    float xx = x0 - x1, yy = y0 - y1, ww = 0.0f, t = 0.0f, q = 0.0f;
    if(xx * (x2 - x1) > 0)
    {
        if(yy * (y2 - y1) > 0)
            if(abs(xx * y) > abs(yy * x))
            {
                x0 = x2;
                x2 = xx + x1;
                y0 = y2;
                y2 = yy + y1;
            }
        if(x0 == x2 || weight == 1.0f)
            t = (x0 - x1) / (float)x;
        else
        {
            q = sqrt(4.0f * weight * weight * (x0 - x1) * (x2 - x1) + (x2 - x0) * (x2 - x0));
            if(x1 < x0) q = -q;
            t = (2.0f * weight * (x0 - x1) - x0 + x2 + q) / (2.0f * (1.0f - weight) * (x2 - x0));
        }
        q = 1.0f / (2.0f * t * (1.0f - t) * (weight - 1.0f) + 1.0f);
        xx = (t * t * (x0 - 2.0f * weight * x1 + x2) + 2.0f * t * (weight * x1 - x0) + x0) * q;
        yy = (t * t * (y0 - 2.0f * weight * y1 + y2) + 2.0f * t * (weight * y1 - y0) + y0) * q;
        ww = t * (weight - 1.0f) + 1.0f;
        ww *= ww * q;
        weight = ((1.0f - t) * (weight - 1.0f) + 1.0f) * sqrt(q);
        x = round(xx);
        y = round(yy);
        yy = (xx - x0) * (y1 - y0) / (x1 - x0) + y0;
        DrawQuadRationalBezierSegment(x0, y0, x, round(yy), x, y, color, ww, width);
        yy = (xx - x2) * (y1 - y2) / (x1 - x2) + y2;
        y1 = round(yy);
        x0 = x1 = x;
        y0 = y;
    }
    if((y0 - y1) * (y2 - y1) > 0)
    {
        if(y0 == y2 || weight == 1.0f)
            t = (y0 - y1) / (y0 - 2.0f * y1 + y2);
        else
        {
            q = sqrt(4.0f * weight * weight * (y0 - y1) * (y2 - y1) + (y2 - y0) * (y2 - y0));
            if(y1 < y0) q = -q;
            t = (2.0f * weight * (y0 - y1) - y0 + y2 + q) / (2.0f * (1.0f - weight) * (y2 - y0));
        }
        q = 1.0f / (2.0f * t * (1.0f - t) * (weight - 1.0f) + 1.0f);
        xx = (t * t * (x0 - 2.0f * weight * x1 + x2) + 2.0f * t * (weight * x1 - x0) + x0) * q;
        yy = (t * t * (y0 - 2.0f * weight * y1 + y2) + 2.0f * t * (weight * y1 - y0) + y0) * q;
        ww = t * (weight - 1.0f) + 1.0f;
        ww *= ww * q;
        weight = ((1.0f - t) * (weight - 1.0f) + 1.0f) * sqrt(q);
        x = round(xx);
        y = round(yy);
        xx = (x1 - x0) * (yy - y0) / (y1 - y0) + x0;
        DrawQuadRationalBezierSegment(x0, y0, round(xx), y, x, y, color, ww, width);
        xx = (x1 - x2) * (yy - y2) / (y1 - y2) + x2;
        x1 = round(xx);
        x0 = x;
        y0 = y1 = y;
    }
    DrawQuadRationalBezierSegment(x0, y0, x1, y1, x2, y2, color, weight * weight, width);
}

inline void Window::DrawTriangle(std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, const Color& color)
{
    auto drawLine = [this, color](std::int32_t sx, std::int32_t ex, std::int32_t y)
    {
        if(sx > ex) std::swap(sx, ex); 
        for(std::int32_t x = sx; x <= ex; x++) SetPixel(x, y, color);
    };
    if(y1 < y0) 
    {
        std::swap(y0, y1); 
        std::swap(x0, x1);
    }
    if(y2 < y0) 
    {   
        std::swap(y0, y2); 
        std::swap(x0, x2);
    }
    if(y2 < y1) 
    {
        std::swap(y2, y1); 
        std::swap(x2, x1);
    }
    const float dx0 = (x2 - x0) / (y2 - y0 + 1.0f);
    const float dx1 = (x1 - x0) / (y1 - y0 + 1.0f);
    const float dx2 = (x2 - x1) / (y2 - y1 + 1.0f);
    float sx = x0;
    float ex = x0 + dx1;
    for(std::int32_t y = y0; y <= y2; y++)
    {
        drawLine(sx, ex, y);
        sx += dx0;
        ex += y < y1 ? dx1 : dx2;
    }
}

void Window::DrawTexturedTriangle(const Sprite& sprite,
    ivec2 pos0, vec3 norm0, vec3 tex0, vec4 col0,
    ivec2 pos1, vec3 norm1, vec3 tex1, vec4 col1,
    ivec2 pos2, vec3 norm2, vec3 tex2, vec4 col2)
{
    //TODO: Implement shader-like lighting
    if(pos1.y < pos0.y)
    {
        std::swap(pos0, pos1);
        std::swap(norm0, norm1);
        std::swap(tex0, tex1);
        std::swap(col0, col1);
    }
    if(pos2.y < pos0.y)
    {
        std::swap(pos0, pos2);
        std::swap(norm0, norm2);
        std::swap(tex0, tex2);
        std::swap(col0, col2);
    }
    if(pos2.y < pos1.y)
    {
        std::swap(pos1, pos2);
        std::swap(norm1, norm2);
        std::swap(tex1, tex2);
        std::swap(col1, col2);
    }
    Layer& buffer = m_vecDrawTargets[m_drawTarget];
    const vec2 size = sprite.GetSize();
    const std::int32_t width = GetWidth();
    auto drawLine = [&](std::int32_t sx, std::int32_t ex, std::int32_t y, vec3 st, vec3 et, vec3 sn, vec3 en, vec4 sc, vec4 ec)
    {
        if(sx > ex)
    	{
    		std::swap(sx, ex);
    		std::swap(st, et);
            std::swap(sc, ec);
            std::swap(sn, en);
    	}
    	vec3 tex, norm;
    	double t = 0.0;
        const double dt = 1.0 / (double)(ex - sx);
        for(std::int32_t x = sx; x <= ex; x++)
    	{
            tex = Lerp(st, et, t);
            norm = Lerp(sn, en, t);
            if(m_depthBuffer[y * width + x] < tex.z)
            {
                buffer.SetPixel(x, y, sprite.GetPixel(size * tex.xy / tex.z) * Lerp(sc, ec, t));
                m_depthBuffer[y * width + x] = tex.z;
            }
            t += dt;
    	}
    };
    const float dy0 = pos2.y - pos0.y + 1.0f;
    const float dy1 = pos1.y - pos0.y + 1.0f;
    const float dy2 = pos2.y - pos1.y + 1.0f;
    const float dx0 = (pos2.x - pos0.x) / dy0;
    const float dx1 = (pos1.x - pos0.x) / dy1;
    const float dx2 = (pos2.x - pos1.x) / dy2;
    const vec3 dn0 = (norm2 - norm0) / dy0;
    const vec3 dn1 = (norm1 - norm0) / dy1;
    const vec3 dn2 = (norm2 - norm1) / dy2;
    const vec3 dt0 = (tex2 - tex0) / dy0;
    const vec3 dt1 = (tex1 - tex0) / dy1;
    const vec3 dt2 = (tex2 - tex1) / dy2;
    const vec4 dc0 = (col2 - col0) / dy0;
    const vec4 dc1 = (col1 - col0) / dy1;
    const vec4 dc2 = (col2 - col1) / dy2;
    float sx = pos0.x, ex = pos0.x + dx1;
    vec3 st = tex0, et = tex0 + dt1;
    vec3 sn = norm0, en = norm0 + dn1;
    vec4 sc = col0, ec = col0 + dc1;
    for(std::int32_t y = pos0.y; y <= pos2.y; y++)
    {
        drawLine(sx, ex, y, st, et, sn, en, sc, ec);
        sx += dx0;
        st += dt0;
        sn += dn0;
        sc += dc0;
        ex += y < pos1.y ? dx1 : dx2;
        et += y < pos1.y ? dt1 : dt2;
        en += y < pos1.y ? dn1 : dn2;
        ec += y < pos1.y ? dc1 : dc2;
    }
}

inline void Window::DrawTriangleOutline(std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, const Color& color, float width)
{
    DrawLine(x0, y0, x1, y1, color, width);
    DrawLine(x0, y0, x2, y2, color, width);
    DrawLine(x1, y1, x2, y2, color, width);
}

inline void Window::DrawSprite(const Sprite& sprite, Transform<float, 2>& transform, const Rect<std::int32_t>& src, const Flip& flip, float ox, float oy, const std::array<Color, 4>& colors)
{
    if(src.size.x == 0 || src.size.y == 0) return;
    const dvec2 step = 1.0 / sprite.GetSize();
    const vec2 norm = {src.size.x * ox, src.size.y * oy};
    const vec2 inv = {src.size.x * (1.0f - ox), src.size.y * (1.0f - oy)};
    vec2 start, end, p;
    p = start = transform.Forward(-norm);
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(inv);
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(-norm.w, inv.h);
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(inv.w, -norm.h);
    start = Min(p, start); end = Max(p, end);
    transform.Invert();
    if(end.x < start.x) std::swap(end.x, start.x);
    if(end.y < start.y) std::swap(end.y, start.y);
    for(float i = start.x; i < end.x; ++i)
        for(float j = start.y; j < end.y; ++j)
        {
            const vec2 o = transform.Backward(i, j);
            const std::int32_t u = src.pos.x + (flip & Flip::Horizontal ? inv.w - ceil(o.x) : norm.w + floor(o.x));
            const std::int32_t v = src.pos.y + (flip & Flip::Vertical ? inv.h - ceil(o.y) : norm.h + floor(o.y));
            if(src.Contains(u, v)) SetPixel(i, j, sprite.GetPixel(u, v) *
                Lerp(Lerp(colors[0], colors[3], o.y * step.y), Lerp(colors[1], colors[2], o.y * step.y), o.x * step.x));
        }
}

inline void Window::DrawSprite(const Sprite& sprite, Transform<float, 2>& transform, const Flip& flip, float ox, float oy, const std::array<Color, 4>& colors)
{
    DrawSprite(sprite, transform, sprite.GetRect(), flip, ox, oy, colors);
}

inline void Window::DrawSprite(std::int32_t x, std::int32_t y, const Sprite& sprite, float sx, float sy, const Flip& flip, float ox, float oy, const std::array<Color, 4>& colors)
{
    const vec2 size = {sx * sprite.GetWidth(), sy * sprite.GetHeight()};
    DrawSprite({{x - size.x * ox, y - size.y * oy}, size}, sprite, flip, colors);
}

inline void Window::DrawSprite(std::int32_t x, std::int32_t y, const Rect<std::int32_t>& src, const Sprite& sprite, float sx, float sy, const Flip& flip, float ox, float oy, const std::array<Color, 4>& colors)
{
    if(src.size.x == 0 || src.size.y == 0) return;
    const vec2 size = {src.size.x * sx, src.size.y * sy};
    DrawSprite({{x - size.x * ox, y - size.y * oy}, size}, src, sprite, flip, colors);
}

inline void Window::DrawSprite(const Rect<std::int32_t>& dst, const Sprite& sprite, const Flip& flip, const std::array<Color, 4>& colors)
{
    DrawSprite(dst, sprite.GetRect(), sprite, flip, colors);
}

inline void Window::DrawSprite(const Rect<std::int32_t>& dst, const Rect<std::int32_t>& src, const Sprite& sprite, const Flip& flip, const std::array<Color, 4>& colors)
{
    if(dst.size.x == 0 || dst.size.y == 0 || src.size.x == 0 || src.size.y == 0) return;    
    const vec2 scale = (vec2)dst.size / src.size;
    const ivec2 p = {flip & Flip::Horizontal ? -1 : 1, flip & Flip::Vertical ? -1 : 1};
    const ivec2 d = {dst.pos.x + (flip & Flip::Horizontal ? dst.size.x : 0), dst.pos.y + (flip & Flip::Vertical ? dst.size.y : 0)};
    const dvec2 step = 1.0 / dst.size;
    for(std::int32_t x = 0; x < dst.size.x; x++)
        for(std::int32_t y = 0; y < dst.size.y; y++)
        {
            const ivec2 pos = {x, y};
            const vec2 o = floor(pos / scale);
            SetPixel(d + pos * p, sprite.GetPixel(src.pos.x + o.x, src.pos.y + o.y) *
                Lerp(Lerp(colors[0], colors[3], y * step.y), Lerp(colors[1], colors[2], y * step.y), x * step.x));
        }
}

inline void Window::DrawCharacter(std::int32_t x, std::int32_t y, char c, const Flip& flip, float sx, float sy, const Color& color, float ox, float oy)
{
    DrawCharacter({{x - g_kDefaultFontSize.x * sx * ox, y - g_kDefaultFontSize.y * sy * oy}, {GetHorizontalCharSize(c, sx), sy * g_kDefaultFontSize.y}}, c, flip, color);
}

inline void Window::DrawCharacter(Transform<float, 2>& transform, char c, const Flip& flip, const Color& color, float ox, float oy)
{
    const vec2 norm = {g_kDefaultFontSize.x * ox, g_kDefaultFontSize.y * oy};
    const vec2 inv = {g_kDefaultFontSize.x * (1.0f - ox), g_kDefaultFontSize.y * (1.0f - oy)};
    vec2 start, end, p;
    p = start = transform.Forward(-norm);
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(inv);
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(-norm.w, inv.h);
    start = Min(p, start); end = Max(p, end);
    p = transform.Forward(inv.w, -norm.h);
    start = Min(p, start); end = Max(p, end);
    transform.Invert();
    if(end.x < start.x) std::swap(end.x, start.x);
    if(end.y < start.y) std::swap(end.y, start.y);
    for(float i = start.x; i < end.x; ++i)
        for(float j = start.y; j < end.y; ++j)
        {
            const vec2 o = transform.Backward(i, j);
            const std::int32_t u = flip & Flip::Horizontal ? norm.w + floor(o.x) : inv.w - ceil(o.x);
            const std::int32_t v = flip & Flip::Vertical ? norm.h + floor(o.y) : inv.h - ceil(o.y);
            if(Rect<std::int32_t>{ivec2::Zero(), g_kDefaultFontSize - 1}.Contains(u, v) && g_kDefaultFontData[(int)c - 32][v] & (1 << u))
                SetPixel(i, j, color);
        }
}

inline void Window::DrawText(std::int32_t x, std::int32_t y, const std::string& text, const Flip& flip, float sx, float sy, const Color& color, float ox, float oy)
{
    const vec2 size = GetStringSize(text, sx, sy);
    DrawText({{x - size.x * ox, y - size.y * oy}, size}, text, flip, color);
}

inline void Window::DrawCharacter(const Rect<std::int32_t>& dst, char c, const Flip& flip, const Color& color)
{
    if(dst.size.x == 0 || dst.size.y == 0 || std::isspace(c)) return;
    const vec2 scale = (vec2)dst.size / g_kDefaultFontSize;
    const ivec2 p = {flip & Flip::Horizontal ? 1 : -1, flip & Flip::Vertical ? 1 : -1};
    const ivec2 d = {dst.pos.x + (flip & Flip::Horizontal ? 0 : dst.size.x), dst.pos.y + (flip & Flip::Vertical ? 0 : dst.size.y)};
    for(std::int32_t x = 0; x < dst.size.x; x++)
        for(std::int32_t y = 0; y < dst.size.y; y++)
        {
            const vec2 pos = {x, y};
            const ivec2 o = floor(pos / scale);
            if(g_kDefaultFontData[(int)c - 32][o.y] & (1 << o.x))
                SetPixel(d + pos * p, color);
        }
}

inline void Window::DrawCharacter(std::int32_t x, std::int32_t y, char c, const Flip& flip, float rotation, float sx, float sy, const Color& color, float ox, float oy)
{
    if(std::isspace(c)) return;
    if(NotRotated(rotation)) return DrawCharacter(x, y, c, flip, sx, sy, color, ox, oy);
    Transform<float, 2> transform;
    transform.Translate(x, y);
    transform.Rotate(rotation);
    transform.Scale(sx, sy);
    DrawCharacter(transform, c, flip, color, ox, oy);
}

inline void Window::DrawText(std::int32_t x, std::int32_t y, const std::string& text, const Flip& flip, float rotation, float sx, float sy, const Color& color, float ox, float oy)
{
    if(text.empty()) return;
    if(NotRotated(rotation)) return DrawText(x, y, text, flip, sx, sy, color, ox, oy);
    Transform<float, 2> transform;
    transform.Translate(x, y);
    transform.Rotate(rotation);
    transform.Scale(sx, sy);
    DrawText(transform, text, flip, color, ox, oy);
}

inline void Window::DrawText(Transform<float, 2>& transform, const std::string& text, const Flip& flip, const Color& color, float ox, float oy)
{
    if(text.empty()) return;
    transform.Invert();
    vec2 pos = vec2::Zero();
    auto drawCharacter = [this, &pos, &transform, &color, &flip](char c) -> void
    {
        if(std::isspace(c)) return;
        const Rect<float> dst = Rect<float>{vec2::Zero(), g_kDefaultFontSize}.Transform(transform);
        for(float i = 0; i < dst.size.x; ++i)
            for(float j = 0; j < dst.size.y; ++j)
            {
                const vec2 o = transform.Backward(dst.pos.x + i, dst.pos.y + j);
                const std::int32_t u = flip & Flip::Horizontal ? floor(o.x) : g_kDefaultFontSize.x - ceil(o.x);
                const std::int32_t v = flip & Flip::Vertical ? floor(o.y) : g_kDefaultFontSize.y - ceil(o.y);
                if(Rect<std::int32_t>{ivec2::Zero(), g_kDefaultFontSize - 1}.Contains(u, v) && g_kDefaultFontData[(int)c - 32][v] & (1 << u))
                    SetPixel(dst.pos.x + pos.x + i, dst.pos.y + pos.y + j, color);
            }
    };
    const vec2 scale = transform.GetScale();
    const vec2 size = GetStringSize(text, scale);
    const vec2 v = vec2::FromAngle(transform.GetRotation());
    const ivec2 d = {flip & Flip::Horizontal ? -1 : 1, flip & Flip::Vertical ? -1 : 1};
    const vec2 s = g_kDefaultFontSize * scale;
    vec2 p = pos = Rotate(transform.GetRotation(), flip & Flip::Horizontal ? size.x - s.x : 0, flip & Flip::Vertical ? size.y - s.y : 0, size.x * ox, size.y * oy);
    for(char c : text)
    {
        drawCharacter(c);
        if(c == '\n')
            pos = p += v.Perp() * (g_kDefaultFontSize.y + 1) * scale.h * d.y;
        else if(c == '\v')
            pos = p += v.Perp() * g_kDefaultVerticalTabSpace * scale.h * d.y;
        else
            pos += v * GetHorizontalCharSize(c, scale.w) * d.x;
    }
}

inline void Window::DrawText(Transform<float, 2>& transform, const std::string& text, const Flip& flip, const Color& color, const vec2& origin)
{
    DrawText(transform, text, flip, color, origin.x, origin.y);
}

inline void Window::DrawText(const Rect<std::int32_t>& dst, const std::string& text, const Flip& flip, const Color& color)
{
    if(dst.size.x == 0 || dst.size.y == 0 || text.empty()) return;
    const vec2 scale = (vec2)dst.size / GetStringSize(text, vec2::One());
    const vec2 s = g_kDefaultFontSize * scale;
    const ivec2 d = {flip & Flip::Horizontal ? -1 : 1, flip & Flip::Vertical ? -1 : 1};
    const vec2 p = vec2{dst.pos.x + (flip & Flip::Horizontal ? dst.size.x - s.x : 0), dst.pos.y + (flip & Flip::Vertical ? dst.size.y - s.y : 0)};
    vec2 pos = p;
    for(char c : text)
    {
        DrawCharacter({pos, s}, c, flip, color);
        if(c == '\n')
        {
            pos.y += (g_kDefaultFontSize.y + 1) * scale.h * d.y;
            pos.x = p.x;
        }
        else if(c == '\v')
        {
            pos.y += g_kDefaultVerticalTabSpace * scale.h * d.y;
            pos.x = p.x;
        }
        else
            pos.x += GetHorizontalCharSize(c, scale.w) * d.x;
    }
}

Sprite Window::CreateLabelFromText(const std::string& text, const Flip& flip, const vec2& scale, const Color& color, const Color& colBackground)
{
    const vec2 size = GetStringSize(text, scale);
    Sprite res = Sprite(size);
    auto drawCharacter = [&res, &color, &flip](const Rect<std::int32_t>& dst, char c) -> void
    {
        if(dst.size.x == 0 || dst.size.y == 0 || std::isspace(c)) return;
        const vec2 scale = (vec2)dst.size / g_kDefaultFontSize;
        const ivec2 p = {flip & Flip::Horizontal ? 1 : -1, flip & Flip::Vertical ? 1 : -1};
        const ivec2 d = {dst.pos.x + (flip & Flip::Horizontal ? 0 : dst.size.x), dst.pos.y + (flip & Flip::Vertical ? 0 : dst.size.y)};
        for(std::int32_t x = 0; x < dst.size.x; x++)
            for(std::int32_t y = 0; y < dst.size.y; y++)
            {
                const vec2 pos = {x, y};
                const ivec2 o = floor(pos / scale);
                if(g_kDefaultFontData[(int)c - 32][o.y] & (1 << o.x))
                    res.SetPixel(d + pos * p, color);
            }
    };
    res.Clear(colBackground);
    const vec2 s = g_kDefaultFontSize * scale;
    const ivec2 d = {flip & Flip::Horizontal ? -1 : 1, flip & Flip::Vertical ? -1 : 1};
    const vec2 p = {flip & Flip::Horizontal ? size.x - s.x : 0, flip & Flip::Vertical ? size.y - s.y : 0};
    vec2 pos = p;
    for(char c : text)
    {
        drawCharacter({pos, s}, c);
        if(c == '\n')
        {
            pos.y += (g_kDefaultFontSize.y + 1) * scale.h * d.y;
            pos.x = p.x;
        }
        else if(c == '\v')
        {
            pos.y += g_kDefaultVerticalTabSpace * scale.h * d.y;
            pos.x = p.x;
        }
        else
            pos.x += GetHorizontalCharSize(c, scale.w) * d.x;
    }
    return res;
}

inline void Window::SetPixel(const ivec2& pos, const Color& color)
{
    SetPixel(pos.x, pos.y, color);
}

inline void Window::SetAntiAliasedPixel(const ivec2& pos, const Color& color)
{
    SetAntiAliasedPixel(pos.x, pos.y, color);
}

inline const Color& Window::GetPixel(const ivec2& pos) const
{
    return GetPixel(pos.x, pos.y);
}

inline bool Window::ClipLine(ivec2& start, ivec2& end)
{
    return ClipLine(start.x, start.y, end.x, end.y);
}

inline void Window::DrawLine(const ivec2& start, const ivec2& end, const Color& color, float width)
{
    DrawLine(start.x, start.y, end.x, end.y, color, width);
}

inline void Window::DrawRect(const ivec2& pos, const ivec2& size, const Color& color)
{
    DrawRect(pos.x, pos.y, size.w, size.h, color);
}

inline void Window::DrawRectOutline(const ivec2& pos, const ivec2& size, const Color& color, float angle, float width, const vec2& origin)
{
    DrawRectOutline(pos.x, pos.y, size.w, size.h, color, angle, width, origin.x, origin.y);
}

inline void Window::DrawCircle(const ivec2& center, std::int32_t radius, const Color& color)
{
    DrawCircle(center.x, center.y, radius, color);
}

inline void Window::DrawCircleOutline(const ivec2& center, std::int32_t radius, const Color& color)
{
    DrawCircleOutline(center.x, center.y, radius, color);
}

inline void Window::DrawEllipse(const ivec2& center, const ivec2& size, const Color& color)
{
    DrawEllipse(center.x, center.y, size.x, size.y, color);
}

inline void Window::DrawEllipseOutline(const ivec2& center, const ivec2& size, const Color& color)
{
    DrawEllipseOutline(center.x, center.y, size.x, size.y, color);
}

inline void Window::DrawQuadBezierCurve(const ivec2& pos0, const ivec2& pos1, const ivec2& pos2, const Color& color, float width)
{
    DrawQuadRationalBezierCurve(pos0.x, pos0.y, pos1.x, pos1.y, pos2.x, pos2.y, color, 1.0f, width);
}

inline void Window::DrawQuadBezierSegment(const ivec2& pos0, const ivec2& pos1, const ivec2& pos2, const Color& color, float width)
{
    DrawQuadRationalBezierSegment(pos0.x, pos0.y, pos1.x, pos1.y, pos2.x, pos2.y, color, 1.0f, width);
}

inline void Window::DrawQuadRationalBezierCurve(const ivec2& pos0, const ivec2& pos1, const ivec2& pos2, const Color& color, float weight, float width)
{
    DrawQuadRationalBezierCurve(pos0.x, pos0.y, pos1.x, pos1.y, pos2.x, pos2.y, color, weight, width);
}

inline void Window::DrawQuadRationalBezierSegment(const ivec2& pos0, const ivec2& pos1, const ivec2& pos2, const Color& color, float weight, float width)
{
    DrawQuadRationalBezierSegment(pos0.x, pos0.y, pos1.x, pos1.y, pos2.x, pos2.y, color, weight, width);
}

inline void Window::DrawTriangle(const ivec2& pos0, const ivec2& pos1, const ivec2& pos2, const Color& color)
{
    DrawTriangle(pos0.x, pos0.y, pos1.x, pos1.y, pos2.x, pos2.y, color);
}

inline void Window::DrawTriangleOutline(const ivec2& pos0, const ivec2& pos1, const ivec2& pos2, const Color& color, float width)
{
    DrawTriangleOutline(pos0.x, pos0.y, pos1.x, pos1.y, pos2.x, pos2.y, color, width);
}

inline void Window::DrawSprite(const ivec2& pos, const Sprite& sprite, const vec2& scale, const Flip& flip, const vec2& origin, const std::array<Color, 4>& colors)
{
    DrawSprite(pos.x, pos.y, sprite, scale.x, scale.y, flip, origin.x, origin.y, colors);
}

inline void Window::DrawSprite(const ivec2& pos, const Rect<std::int32_t>& src, const Sprite& sprite, const vec2& scale, const Flip& flip, const vec2& origin, const std::array<Color, 4>& colors)
{
    DrawSprite(pos.x, pos.y, src, sprite, scale.x, scale.y, flip, origin.x, origin.y, colors);
}

inline void Window::DrawSprite(const Sprite& sprite, Transform<float, 2>& transform, const Rect<std::int32_t>& src, const Flip& flip, const vec2& origin, const std::array<Color, 4>& colors)
{
    DrawSprite(sprite, transform, src, flip, origin.x, origin.y, colors);
}

inline void Window::DrawSprite(const Sprite& sprite, Transform<float, 2>& transform, const Flip& flip, const vec2& origin, const std::array<Color, 4>& colors)
{
    DrawSprite(sprite, transform, sprite.GetRect(), flip, origin.x, origin.y, colors);
}

inline void Window::DrawCharacter(const ivec2& pos, char c, const Flip& flip, const vec2& scale, const Color& color, const vec2& origin)
{
    DrawCharacter(pos.x, pos.y, c, flip, scale.x, scale.y, color, origin.x, origin.y);
}

inline void Window::DrawCharacter(const ivec2& pos, char c, const Flip& flip, float rotation, const vec2& scale, const Color& color, const vec2& origin)
{
    DrawCharacter(pos.x, pos.y, c, flip, rotation, scale.x, scale.y, color, origin.x, origin.y);
}

inline void Window::DrawCharacter(Transform<float, 2>& transform, char c, const Flip& flip, const Color& color, const vec2& origin)
{
    DrawCharacter(transform, c, flip, color, origin.x, origin.y);
}

inline void Window::DrawText(const ivec2& pos, const std::string& text, const Flip& flip, float rotation, const vec2& scale, const Color& color, const vec2& origin)
{
    DrawText(pos.x, pos.y, text, flip, rotation, scale.x, scale.y, color, origin.x, origin.y);
}

inline void Window::DrawText(const ivec2& pos, const std::string& text, const Flip& flip, const vec2& scale, const Color& color, const vec2& origin)
{
    DrawText(pos.x, pos.y, text, flip, scale.x, scale.y, color, origin.x, origin.y);
}

inline void Window::DrawSkybox()
{
    if(!m_skyboxCubeMap) return;
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
    SetShader(5);
    m_skyboxVAO.Bind();
    glDrawArrays(GL_POINTS, 0, 1);
    m_skyboxVAO.Unbind();
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
}