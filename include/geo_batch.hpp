#ifndef GEO_BATCH_HPP
#define GEO_BATCH_HPP

inline constexpr std::int32_t g_kCircleVertexCount = 60;

enum class GeoDrawMode : std::uint8_t
{
    Rect,
    Triangle,
    Line,
    Circle,
    Point,
    None
};

struct geo_batch_vertex
{
    vec4 position;
    vec4 color;
};

extern const std::unordered_map<GeoDrawMode, std::function<void(const std::size_t&, std::vector<std::uint16_t>&)>> g_kMapIndexGenFunc;

const std::unordered_map<GeoDrawMode, std::int32_t> g_kMapRenderMode = 
{
    {GeoDrawMode::Rect, GL_TRIANGLES},
    {GeoDrawMode::Triangle, GL_TRIANGLES},
    {GeoDrawMode::Line, GL_LINES},
    {GeoDrawMode::Circle, GL_TRIANGLES},
    {GeoDrawMode::Point, GL_POINTS},
    {GeoDrawMode::None, -1}
};

struct GeometryBatch
{
    VAO m_vao;
    Window* m_windowHandle = nullptr;
    Buffer<geo_batch_vertex, GL_ARRAY_BUFFER> m_vbo;
    Buffer<std::uint16_t, GL_ELEMENT_ARRAY_BUFFER> m_ebo;
    GeoDrawMode m_currDrawMode = GeoDrawMode::None;
    std::vector<geo_batch_vertex> m_vecVertices;
    std::vector<std::uint16_t> m_vecIndices;
    Pass m_passMode = Pass::Pass2D;
    float m_lineWidth = 1.0f;
    inline GeometryBatch() = default;
    GeometryBatch(Window* m_windowHandle);
    void DrawPoint(const vec2& pos, const vec4& color, float depth = 0.0f);
    void DrawLine(const vec2& start, const vec2& end, const vec4& color, float width = 1.0f, float depth = 0.0f);
    void DrawCircle(const vec2& center, float radius, const vec4& color, float depth = 0.0f);
    void DrawEllipse(const vec2& center, const vec2& size, const vec4& color, float depth = 0.0f);
    void DrawPolygon(const std::vector<vec2>& points, const std::vector<vec4>& colors, float depth = 0.0f);
    void DrawRect(const vec2& pos, const vec2& size, float rotation, const vec4& color, float depth = 0.0f);
    void DrawGradientRect(const vec2& size, const vec2& pos, float rotation, const std::array<vec4, 4>& colors, float depth = 0.0f);
    void DrawGradientTriangle(const vec2& pos0, const vec2& pos1, const vec2& pos2, const std::array<vec4, 3>& colors, float depth = 0.0f);
    void DrawTriangleOutline(const vec2& pos0, const vec2& pos1, const vec2& pos2, const vec4& color, float width = 1.0f, float depth = 0.0f);
    void DrawTriangle(const vec2& pos0, const vec2& pos1, const vec2& pos2, const vec4& color, float depth = 0.0f);
    void DrawRectOutline(const vec2& pos, const vec2& size, const vec4& color, float width = 1.0f, float depth = 0.0f);
    void DrawPoint(const vec3& pos, const vec4& color);
    void DrawLine(const vec3& start, const vec3& end, const vec4& color, float width = 1.0f);
    void DrawCircle(float radius, const vec3& pos, const vec3& rotation, const vec4& color);
    void DrawEllipse(const vec2& size, const vec3& pos, const vec3& rotation, const vec4& color);
    void DrawRect(const vec2& size, const vec3& pos, const vec3& rotation, const vec4& color);
    void DrawTriangle(const vec3& pos0, const vec3& pos1, const vec3& pos2, const vec4& color);
    void DrawGradientRect(const vec2& size, const vec3& pos, const vec3& rotation, const std::array<vec4, 4>& colors);
    void DrawGradientTriangle(const vec3& pos0, const vec3& pos1, const vec3& pos2, const std::array<vec4, 3>& colors);
    void DrawPolygon(const std::vector<vec3>& points, const std::vector<vec4>& colors);
    void Flush();
};

#endif