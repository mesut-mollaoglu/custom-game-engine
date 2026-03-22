#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <vector>
#include <cstdint>
#include <functional>
#include <chrono>
#include <linalg/vector.hpp>
#include <linalg/frustum.hpp>

extern const linalg::vec3 g_kDefaultUpVector;
extern const linalg::vec3 g_kDefaultCameraPos;
extern const linalg::ivec2 g_kDefaultFontSize;
extern const uint8_t g_kDefaultFontData[95][13];

constexpr float GetHorizontalCharSize(char c, float size);
linalg::vec2 GetStringSize(const std::string &text, float sx, float sy);
linalg::vec2 GetStringSize(const std::string &text, const linalg::vec2 &scale);

linalg::vec2 ScreenToWorldSize(const linalg::vec2 &size, const linalg::vec2 &scrSize);
linalg::ivec2 WorldToScreenSize(const linalg::vec2 &size, const linalg::vec2 &scrSize);
linalg::vec2 ScreenToWorldPos(const linalg::vec2 &pos, const linalg::vec2 &scrSize);
linalg::ivec2 WorldToScreenPos(const linalg::vec2 &pos, const linalg::vec2 &scrSize);

class Window;

struct Framebuffer
{
    uint32_t id, rbo;
    std::vector<uint32_t> renderTargets;
    int32_t width = 0, height = 0;
    inline Framebuffer() = default;
    void Build(const std::vector<GLenum> &attachments);
    Framebuffer(const GLenum &attachment, int32_t width, int32_t height);
    Framebuffer(const std::vector<GLenum> &attachments, int32_t width, int32_t height);
    void Bind();
};

class Camera
{
public:
    linalg::vec3 pos;

protected:
    linalg::Frustum<float> m_camFrustum;
    linalg::mat4 m_matProj, m_matView;
    float m_nearPlane, m_farPlane;
    Window *m_windowHandle;

public:
    linalg::Frustum<float> &GetFrustum();
    const float &GetNearPlane() const;
    const float &GetFarPlane() const;
    const linalg::mat4 &GetViewMatrix() const;
    const linalg::mat4 &GetProjMatrix() const;
    Window *GetWindowHandle();

public:
    virtual void Update() = 0;
    virtual void UpdateInternal() = 0;
    virtual void Reset() = 0;
};

class PerspCamera : public Camera
{
public:
    enum class Mode : uint8_t
    {
        FirstPerson,
        ThirdPerson,
        Custom
    };

private:
    Mode m_camUpdateMode = Mode::FirstPerson;

public:
    linalg::vec3 up, forward, right, dir;
    float sensitivity = 2.5f;
    float speed = 5.0f;

private:
    linalg::vec2 m_prevMousePos;
    float m_fieldOfView;
    std::function<void(PerspCamera *)> m_camUpdateFunc = nullptr;

public:
    inline PerspCamera(const PerspCamera &cam) = default;
    inline PerspCamera(PerspCamera &&cam) = default;
    inline PerspCamera &operator=(const PerspCamera &cam) = default;
    inline PerspCamera &operator=(PerspCamera &&cam) = default;
    inline PerspCamera() = default;
    PerspCamera(Window *window, float near = 0.1f, float far = 100.0f, float fov = 60.0f);

public:
    void SetCameraUpdateMode(const Mode &mode);
    void SetCameraUpdateFunction(std::function<void(PerspCamera *)> &&f);
    const float &GetFieldOfView() const;
    void SetFieldOfView(const float &f);

public:
    void Reset() override;
    void Update() override;
    void UpdateInternal() override;
};

class OrthoCamera : public Camera
{
private:
    std::function<void(OrthoCamera *)> m_camUpdateFunc = nullptr;

public:
    inline OrthoCamera() = default;
    OrthoCamera(Window *window, float near = 0.1f, float far = 100.0f);
    inline OrthoCamera(OrthoCamera &&cam) = default;
    inline OrthoCamera(const OrthoCamera &cam) = default;
    inline OrthoCamera &operator=(const OrthoCamera &cam) = default;
    inline OrthoCamera &operator=(OrthoCamera &&cam) = default;

public:
    void SetCameraUpdateFunction(std::function<void(OrthoCamera *)> &&f);

public:
    void Reset() override;
    void Update() override;
    void UpdateInternal() override;
};

struct default_vertex
{
    linalg::vec4 position;
    linalg::vec2 texcoord;
};

class Layer : public Sprite
{
private:
    uint32_t m_layerId;
    bool m_camEnabled = false;

public:
    inline Layer() = default;
    inline Layer(const Layer &layer) = default;
    inline Layer(Layer &&layer) = default;
    inline Layer &operator=(const Layer &layer) = default;
    inline Layer &operator=(Layer &&layer) = default;
    Layer(int32_t width, int32_t height);
    Layer(const linalg::ivec2 &size);

public:
    uint32_t &GetId();
    const uint32_t &GetId() const;
    bool IsCameraEnabled() const;
};

class Timer
{
private:
    std::chrono::high_resolution_clock::time_point now;
    float m_deltaTime;

public:
    Timer();

public:
    const float &GetDeltaTime() const;
    void Update();
};

struct Triangle
{
    linalg::vec4 pos[3];
    linalg::vec3 norm[3];
    linalg::vec3 tex[3];
    linalg::vec4 col[3];
};

enum class Pass : uint8_t
{
    Pass2D,
    Pass3D
};

enum class PostProcMode : uint8_t
{
    None,
    Invert,
    Blur,
    GaussianBlur,
    EdgeDetection,
    Sharpen,
    Emboss,
    Monochrome,
    Sepia,
    Dilation
};

enum class PixelMode : uint8_t
{
    Normal,
    Mask,
    Alpha,
    Custom
};

enum class Flip : uint8_t
{
    None = 0,
    Horizontal = 1,
    Vertical = 2
};

enum class Key : uint8_t
{
    Pressed,
    Held,
    Released,
    None
};

DEFINE_ENUM_OPERATORS(Flip)

class Window
{
public:
    void Begin();
    void End();
    void Start(int32_t width, int32_t height, const char *name);
    void Clear(const linalg::vec4 &color);
    void DrawLayers();
    void EnableStencil(bool enable);
    void EnableDepth(bool enable);
    const int32_t &GetWidth() const;
    const int32_t &GetHeight() const;
    const dvec2 GetMousePos() const;
    const linalg::ivec2 GetScreenSize() const;
    float GetAspectRatio() const;
    const Rect<int32_t> &GetViewport() const;
    float GetDeltaTime() const;
    Key GetKey(int key);
    Key GetMouseButton(int button);
    const Sprite::SampleMode &GetSampleMode() const;
    void SetSampleMode(const Sprite::SampleMode &sampleMode);
    Layer &GetLayer(const size_t &index);
    void SetCurrentLayer(const size_t &index);
    void CreateFBO(const GLenum &attachment);
    void CreateFBO(const std::vector<GLenum> &attachments);
    void BindFBO(const size_t &index);
    void UnbindFBO();
    inline GLFWwindow *GetHandle();
    void CreateLayer(int32_t width = 0, int32_t height = 0);
    void SetShader(const MapKey &key);
    Shader *GetActiveShader();
    void SetPerspCam(const size_t &index);
    void SetOrthoCam(const size_t &index);
    PerspCamera &GetPerspCam();
    OrthoCamera &GetOrthoCam();
    Frustum<float> &GetActiveFrustum(const Pass &p);
    void SetPixelMode(const PixelMode &mode);
    const PixelMode &GetPixelMode() const;
    void SetPostProcessMode(const PostProcMode &mode);
    const PostProcMode &GetPostProcessMode() const;
    void SetPixel(int32_t x, int32_t y, const Color &color);
    void SetAntiAliasedPixel(int32_t x, int32_t y, const Color &color);
    const Color &GetPixel(int32_t x, int32_t y) const;
    int ClipTriangle(const Plane<float> &plane, Triangle &in, Triangle &out0, Triangle &out1);
    void RasterizeTriangle(const Sprite &sprite, const Triangle &triangle, const mat4 &world = mat4::Identity());
    bool ClipLine(int32_t &sx, int32_t &sy, int32_t &ex, int32_t &ey);
    void DrawLine(int32_t sx, int32_t sy, int32_t ex, int32_t ey, const Color &color, float width = 1.0f);
    void DrawRect(int32_t x, int32_t y, int32_t w, int32_t h, const Color &color);
    void DrawRectOutline(int32_t x, int32_t y, int32_t w, int32_t h, const Color &color, float angle = 0.0f, float width = 1.0f, float ox = 0.0f, float oy = 0.0f);
    void DrawCircle(int32_t cx, int32_t cy, int32_t radius, const Color &color);
    void DrawCircleOutline(int32_t cx, int32_t cy, int32_t radius, const Color &color);
    void DrawTriangle(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2, const Color &color);
    void DrawTriangleOutline(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2, const Color &color, float width = 1.0f);
    void DrawEllipse(int32_t xe, int32_t ye, int32_t rx, int32_t ry, const Color &color);
    void DrawEllipseOutline(int32_t xe, int32_t ye, int32_t rx, int32_t ry, const Color &color);
    void DrawRoundedRect(int32_t x, int32_t y, int32_t w, int32_t h, int32_t rx, int32_t ry, const Color &color);
    void DrawRoundedRectOutline(int32_t xe, int32_t ye, int32_t w, int32_t h, int32_t rx, int32_t ry, const Color &color, float width = 1.0f);
    void DrawQuadBezierCurve(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2, const Color &color, float width = 1.0f);
    void DrawQuadBezierSegment(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2, const Color &color, float width = 1.0f);
    void DrawQuadRationalBezierCurve(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2, const Color &color, float weight = 1.0f, float width = 1.0f);
    void DrawQuadRationalBezierSegment(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2, const Color &color, float weight = 1.0f, float width = 1.0f);
    void DrawSprite(const Sprite &sprite, Transform<float, 2> &transform, const Rect<int32_t> &src, const Flip &flip = Flip::None, float ox = 0.5f, float oy = 0.5f, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(const Sprite &sprite, Transform<float, 2> &transform, const Flip &flip = Flip::None, float ox = 0.5f, float oy = 0.5f, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(int32_t x, int32_t y, const Sprite &sprite, float sx = 1.0f, float sy = 1.0f, const Flip &flip = Flip::None, float ox = 0.5f, float oy = 0.5f, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(int32_t x, int32_t y, const Rect<int32_t> &src, const Sprite &sprite, float sx = 1.0f, float sy = 1.0f, const Flip &flip = Flip::None, float ox = 0.5f, float oy = 0.5f, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(const Rect<int32_t> &dst, const Rect<int32_t> &src, const Sprite &sprite, const Flip &flip = Flip::None, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(const Rect<int32_t> &dst, const Sprite &sprite, const Flip &flip = Flip::None, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawCharacter(int32_t x, int32_t y, char c, const Flip &flip, float sx = 1.0f, float sy = 1.0f, const Color &color = Colors::White, float ox = 0.0f, float oy = 0.0f);
    void DrawCharacter(int32_t x, int32_t y, char c, const Flip &flip, float rotation, float sx = 1.0f, float sy = 1.0f, const Color &color = Colors::White, float ox = 0.0f, float oy = 0.0f);
    void DrawCharacter(const Rect<int32_t> &dst, char c, const Flip &flip, const Color &color = Colors::White);
    void DrawCharacter(Transform<float, 2> &transform, char c, const Flip &flip = Flip::None, const Color &color = Colors::White, float ox = 0.0f, float oy = 0.0f);
    void DrawText(const Rect<int32_t> &dst, const std::string &text, const Flip &flip, const Color &color = Colors::White);
    void DrawText(int32_t x, int32_t y, const std::string &text, const Flip &flip, float rotation, float sx = 1.0f, float sy = 1.0f, const Color &color = Colors::White, float ox = 0.0f, float oy = 0.0f);
    void DrawText(int32_t x, int32_t y, const std::string &text, const Flip &flip, float sx = 1.0f, float sy = 1.0f, const Color &color = Colors::White, float ox = 0.0f, float oy = 0.0f);
    void DrawText(Transform<float, 2> &transform, const std::string &text, const Flip &flip = Flip::None, const Color &color = Colors::White, float ox = 0.0f, float oy = 0.0f);
    void SetPixel(const linalg::ivec2 &pos, const Color &color);
    void SetAntiAliasedPixel(const linalg::ivec2 &pos, const Color &color);
    const Color &GetPixel(const linalg::ivec2 &pos) const;
    bool ClipLine(linalg::ivec2 &start, linalg::ivec2 &end);
    void DrawLine(const linalg::ivec2 &start, const linalg::ivec2 &end, const Color &color, float width = 1.0f);
    void DrawRect(const linalg::ivec2 &pos, const linalg::ivec2 &size, const Color &color);
    void DrawRectOutline(const linalg::ivec2 &pos, const linalg::ivec2 &size, const Color &color, float angle = 0.0f, float width = 1.0f, const linalg::vec2 &origin = linalg::vec2::Zero());
    void DrawCircle(const linalg::ivec2 &center, int32_t radius, const Color &color);
    void DrawCircleOutline(const linalg::ivec2 &center, int32_t radius, const Color &color);
    void DrawEllipse(const linalg::ivec2 &center, const linalg::ivec2 &size, const Color &color);
    void DrawEllipseOutline(const linalg::ivec2 &center, const linalg::ivec2 &size, const Color &color);
    void DrawQuadBezierCurve(const linalg::ivec2 &pos0, const linalg::ivec2 &pos1, const linalg::ivec2 &pos2, const Color &color, float width = 1.0f);
    void DrawQuadBezierSegment(const linalg::ivec2 &pos0, const linalg::ivec2 &pos1, const linalg::ivec2 &pos2, const Color &color, float width = 1.0f);
    void DrawQuadRationalBezierCurve(const linalg::ivec2 &pos0, const linalg::ivec2 &pos1, const linalg::ivec2 &pos2, const Color &color, float weight = 1.0f, float width = 1.0f);
    void DrawQuadRationalBezierSegment(const linalg::ivec2 &pos0, const linalg::ivec2 &pos1, const linalg::ivec2 &pos2, const Color &color, float weight = 1.0f, float width = 1.0f);
    void DrawTriangle(const linalg::ivec2 &pos0, const linalg::ivec2 &pos1, const linalg::ivec2 &pos2, const Color &color);
    void DrawTriangleOutline(const linalg::ivec2 &pos0, const linalg::ivec2 &pos1, const linalg::ivec2 &pos2, const Color &color, float width = 1.0f);
    void DrawSprite(const Sprite &sprite, Transform<float, 2> &transform, const Flip &flip = Flip::None, const linalg::vec2 &origin = {0.5f, 0.5f}, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(const Sprite &sprite, Transform<float, 2> &transform, const Rect<int32_t> &src, const Flip &flip = Flip::None, const linalg::vec2 &origin = {0.5f, 0.5f}, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(const linalg::ivec2 &pos, const Sprite &sprite, const linalg::vec2 &scale = linalg::vec2::One(), const Flip &flip = Flip::None, const linalg::vec2 &origin = {0.5f, 0.5f}, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawSprite(const linalg::ivec2 &pos, const Rect<int32_t> &src, const Sprite &sprite, const linalg::vec2 &scale = linalg::vec2::One(), const Flip &flip = Flip::None, const linalg::vec2 &origin = {0.5f, 0.5f}, const std::array<Color, 4> &colors = {Colors::White, Colors::White, Colors::White, Colors::White});
    void DrawCharacter(const linalg::ivec2 &pos, char c, const Flip &flip = Flip::None, const linalg::vec2 &scale = linalg::vec2::One(), const Color &color = Colors::White, const linalg::vec2 &origin = linalg::vec2::Zero());
    void DrawCharacter(const linalg::ivec2 &pos, char c, const Flip &flip, float rotation, const linalg::vec2 &scale = linalg::vec2::One(), const Color &color = Colors::White, const linalg::vec2 &origin = linalg::vec2::Zero());
    void DrawCharacter(Transform<float, 2> &transform, char c, const Flip &flip = Flip::None, const Color &color = Colors::White, const linalg::vec2 &origin = linalg::vec2::Zero());
    void DrawText(const linalg::ivec2 &pos, const std::string &text, const Flip &flip, float rotation, const linalg::vec2 &scale = linalg::vec2::One(), const Color &color = Colors::White, const linalg::vec2 &origin = linalg::vec2::Zero());
    void DrawText(const linalg::ivec2 &pos, const std::string &text, const Flip &flip = Flip::None, const linalg::vec2 &scale = linalg::vec2::One(), const Color &color = Colors::White, const linalg::vec2 &origin = linalg::vec2::Zero());
    void DrawText(Transform<float, 2> &transform, const std::string &text, const Flip &flip = Flip::None, const Color &color = Colors::White, const linalg::vec2 &origin = linalg::vec2::Zero());
    Sprite CreateLabelFromText(const std::string &text, const Flip &flip = Flip::None, const linalg::vec2 &scale = linalg::vec2::One(), const Color &color = Colors::White, const Color &colBackground = Colors::Black);
    void DrawTexturedTriangle(const Sprite &sprite,
                              linalg::ivec2 pos0, linalg::vec3 norm0, linalg::vec3 tex0, linalg::vec4 col0,
                              linalg::ivec2 pos1, linalg::vec3 norm1, linalg::vec3 tex1, linalg::vec4 col1,
                              linalg::ivec2 pos2, linalg::vec3 norm2, linalg::vec3 tex2, linalg::vec4 col2);
    virtual void UserStart() = 0;
    virtual void UserUpdate() = 0;
    void DrawSkybox();
    virtual ~Window()
    {
        glfwDestroyWindow(m_windowHandle);
        glfwTerminate();
    }

private:
    bool m_stencilEnabled = false, m_depthEnabled = true;
    std::function<bool(int32_t, int32_t, const Color &)> m_funcDrawPixel = nullptr;
    Rect<int32_t> m_viewport;
    std::unordered_map<int, Key> m_mapKeyboardInput;
    std::unordered_map<int, Key> m_mapMouseInput;
    PixelMode pixelMode = PixelMode::Normal;
    std::vector<Layer> m_vecDrawTargets;
    size_t m_drawTarget = 0;
    GLFWwindow *m_windowHandle;
    std::vector<PerspCamera> vecPerspCameras;
    std::vector<OrthoCamera> vecOrthoCameras;
    size_t activePerspCamera = 0, activeOrthoCamera = 0;
    std::array<PointLight, g_kPointLightCount> m_arrPointLights;
    std::array<DirectionalLight, g_kDirLightCount> m_arrDirLights;
    std::array<SpotLight, g_kSpotLightCount> m_arrSpotLights;
    std::vector<Framebuffer> m_vecFramebuffers;
    Buffer<default_vertex, GL_ARRAY_BUFFER> m_quadVBO;
    PostProcMode m_postProcMode = PostProcMode::None;
    ShaderManager shaderManager;
    uint32_t m_skyboxCubeMap = 0;
    std::vector<float> m_depthBuffer;
    VAO m_quadVAO;
    VAO m_skyboxVAO;
    Timer timer;
};

#endif