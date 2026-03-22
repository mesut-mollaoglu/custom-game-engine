const std::unordered_map<GeoDrawMode, std::function<void(const std::size_t&, std::vector<std::uint16_t>&)>> g_kMapIndexGenFunc = 
{
    {
        GeoDrawMode::Rect,
        [](const std::size_t& size, std::vector<std::uint16_t>& m_vecIndices)
        {
            const std::size_t count = (size >> 2) * 6;
            for (std::uint16_t i = 0, offset = 0; i < count; i += 6, offset += 4)
            {
                m_vecIndices.push_back(offset + 0);
                m_vecIndices.push_back(offset + 1);
                m_vecIndices.push_back(offset + 3);
                m_vecIndices.push_back(offset + 0);
                m_vecIndices.push_back(offset + 3);
                m_vecIndices.push_back(offset + 2);
            }
        }
    },
    {
        GeoDrawMode::Triangle,
        [](const std::size_t& size, std::vector<std::uint16_t>& m_vecIndices)
        {
            for(std::uint16_t offset = 0; offset < size; offset += 3)
            {
                m_vecIndices.push_back(offset + 0);
                m_vecIndices.push_back(offset + 1);
                m_vecIndices.push_back(offset + 2);
            }
        }
    },
    {
        GeoDrawMode::Line,
        [](const std::size_t& size, std::vector<std::uint16_t>& m_vecIndices)
        {
            for(std::uint16_t offset = 0; offset < size; offset += 2)
            {
                m_vecIndices.push_back(offset + 0);
                m_vecIndices.push_back(offset + 1);
            }
        }
    },
    {
        GeoDrawMode::Circle,
        [](const std::size_t& size, std::vector<std::uint16_t>& m_vecIndices)
        {
            m_vecIndices.reserve(size * 3);
            const std::int32_t count = size / g_kCircleVertexCount;
            for(std::uint16_t i = 0; i < count; i++)
            {
                const std::uint16_t center = i * g_kCircleVertexCount;
                for(std::uint16_t offset = 0; offset < g_kCircleVertexCount - 2; offset++)
                {
                    m_vecIndices.push_back(center);
                    m_vecIndices.push_back(center + offset + 1);
                    m_vecIndices.push_back(center + offset + 2);
                }
            }
        }
    },
    {
        GeoDrawMode::Point,
        [](const std::size_t& size, std::vector<std::uint16_t>& m_vecIndices)
        {
            for(std::uint16_t offset = 0; offset < size; offset++)
                m_vecIndices.push_back(offset);
        }
    },
    {
        GeoDrawMode::None,
        []([[maybe_unused]] const std::size_t& size, [[maybe_unused]] std::vector<std::uint16_t>& m_vecIndices)
        {
            return;
        }
    },
};

inline GeometryBatch::GeometryBatch(Window* window) : m_windowHandle(window)
{
    m_vao.Build();
    m_vbo.Build(GL_DYNAMIC_DRAW);
    m_ebo.Build(GL_DYNAMIC_DRAW);
    m_vbo.AddAttrib(0, 4, offsetof(geo_batch_vertex, position));
    m_vbo.AddAttrib(1, 4, offsetof(geo_batch_vertex, color));
}

inline void GeometryBatch::DrawPoint(const vec3& pos, const vec4& color)
{
    assert(m_windowHandle);
    if(m_currDrawMode != GeoDrawMode::Point || m_vecVertices.size() + 1 >= g_kMaxGeoBatchVertices) this->Flush();
    m_currDrawMode = GeoDrawMode::Point;
    m_vecVertices.push_back({
        .position = m_windowHandle->GetActiveFrustum(m_passMode).GetMatrix() * vec4{pos, 1.0f},
        .color = color,
    });
}

inline void GeometryBatch::DrawPoint(const vec2& pos, const vec4& color, float depth)
{
    DrawPoint({ScreenToWorldPos(pos, m_windowHandle->GetScreenSize()), depth}, color);
}

inline void GeometryBatch::DrawLine(const vec3& start, const vec3& end, const vec4& color, float width)
{
    assert(m_windowHandle);
    if(m_currDrawMode != GeoDrawMode::Line || m_vecVertices.size() + 2 >= g_kMaxGeoBatchVertices || m_lineWidth != width)
    {
        this->Flush();
        m_lineWidth = width;
    }
    m_currDrawMode = GeoDrawMode::Line;
    const mat4 pv = m_windowHandle->GetActiveFrustum(m_passMode).GetMatrix();
    m_vecVertices.push_back({
        .position = pv * vec4{start, 1.0f},
        .color = color
    });
    m_vecVertices.push_back({
        .position = pv * vec4{end, 1.0f},
        .color = color,
    });
}

inline void GeometryBatch::DrawLine(const vec2& start, const vec2& end, const vec4& color, float width, float depth)
{
    m_passMode = Pass::Pass2D;
    const vec2 scrSize = m_windowHandle->GetScreenSize();
    DrawLine({ScreenToWorldPos(start, scrSize), depth}, {ScreenToWorldPos(end, scrSize), depth}, color, width);
}

inline void GeometryBatch::DrawEllipse(const vec2& center, const vec2& size, const vec4& color, float depth)
{
    m_passMode = Pass::Pass2D;
    const vec2 scrSize = m_windowHandle->GetScreenSize();
    const vec2 invAspect = {scrSize.w / scrSize.h, 1.0f};
    DrawEllipse(ScreenToWorldSize(size, scrSize) * invAspect, {ScreenToWorldPos(center, scrSize) * invAspect, depth}, vec3::Zero(), color);
}

inline void GeometryBatch::DrawEllipse(const vec2& size, const vec3& pos, const vec3& rotation, const vec4& color)
{
    if(m_currDrawMode != GeoDrawMode::Circle || m_vecVertices.size() + g_kCircleVertexCount >= g_kMaxGeoBatchVertices) this->Flush();
    m_currDrawMode = GeoDrawMode::Circle;
    m_vecVertices.reserve(m_vecVertices.size() + g_kCircleVertexCount);
    const vec2 scrSize = m_windowHandle->GetScreenSize();
    const float ang = 360.0f / g_kCircleVertexCount;
    const float aspect = (m_passMode == Pass::Pass3D ? 1.0f : scrSize.h / scrSize.w);
    const mat4 transform = m_windowHandle->GetActiveFrustum(m_passMode).GetMatrix() * GetTranslationMatrix(pos) * mat4::RotationFromEulerAngles(rotation);
    vec4 res;
    for(std::int32_t i = 0; i < g_kCircleVertexCount; i++)
    {
        const vec2 pos = size * vec2{std::cos(ang * i), std::sin(ang * i)};
        res = transform * vec4{pos, 0.0f, 1.0f};
        m_vecVertices.push_back({
            .position = {res.x * aspect, res.yzw},
            .color = color
        });
    }
}

inline void GeometryBatch::DrawCircle(float radius, const vec3& pos, const vec3& rotation, const vec4& color)
{
    DrawEllipse({radius, radius}, pos, rotation, color);
}

inline void GeometryBatch::DrawCircle(const vec2& center, float radius, const vec4& color, float depth)
{
    DrawEllipse(center, {radius, radius}, color, depth);
}

inline void GeometryBatch::DrawRect(const vec2& size, const vec3& pos, const vec3& rotation, const vec4& color)
{
    DrawGradientRect(size, pos, rotation, {color, color, color, color});
}

inline void GeometryBatch::DrawRect(const vec2& pos, const vec2& size, float rotation, const vec4& color, float depth)
{
    m_passMode = Pass::Pass2D;
    const vec2 scrSize = m_windowHandle->GetScreenSize();
    const vec2 invAspect = {scrSize.w / scrSize.h, 1.0f};
    DrawRect(ScreenToWorldSize(size, scrSize) * invAspect, vec3{ScreenToWorldPos(pos, scrSize) * invAspect, depth}, {0.0f, 0.0f, -rotation}, color);
}

inline void GeometryBatch::DrawTriangle(const vec3& pos0, const vec3& pos1, const vec3& pos2, const vec4& color)
{
    DrawGradientTriangle(pos0, pos1, pos2, {color, color, color});
}

inline void GeometryBatch::DrawTriangle(const vec2& pos0, const vec2& pos1, const vec2& pos2, const vec4& color, float depth)
{
    m_passMode = Pass::Pass2D;
    const vec2 scrSize = m_windowHandle->GetScreenSize();
    const vec2 invAspect = {scrSize.w / scrSize.h, 1.0f};
    DrawTriangle(
        {ScreenToWorldPos(pos0, scrSize) * invAspect, depth}, 
        {ScreenToWorldPos(pos1, scrSize) * invAspect, depth}, 
        {ScreenToWorldPos(pos2, scrSize) * invAspect, depth}, 
        color);
}

inline void GeometryBatch::DrawGradientRect(const vec2& size, const vec3& pos, const vec3& rotation, const std::array<vec4, 4>& colors)
{
    assert(m_windowHandle);
    if(m_currDrawMode != GeoDrawMode::Rect || m_vecVertices.size() + 4 >= g_kMaxGeoBatchVertices) this->Flush();
    m_currDrawMode = GeoDrawMode::Rect;
    const vec2 scrSize = m_windowHandle->GetScreenSize();
    const float aspect = (m_passMode == Pass::Pass3D ? 1.0f : scrSize.h / scrSize.w);
    const mat4 transform = m_windowHandle->GetActiveFrustum(m_passMode).GetMatrix() * GetTranslationMatrix(pos) * mat4::RotationFromEulerAngles(rotation);
    vec4 res = transform * vec4{-size.w * 0.5f, size.h * 0.5f, 0.0f, 1.0f};
    m_vecVertices.push_back({
        .position = {res.x * aspect, res.yzw},
        .color = colors[0]
    });
    res = transform * vec4{-size.w * 0.5f, -size.h * 0.5f, 0.0f, 1.0f};
    m_vecVertices.push_back({
        .position = {res.x * aspect, res.yzw},
        .color = colors[1]
    });
    res = transform * vec4{size.w * 0.5f, size.h * 0.5f, 0.0f, 1.0f};
    m_vecVertices.push_back({
        .position = {res.x * aspect, res.yzw},
        .color = colors[2]
    });
    res = transform * vec4{size.w * 0.5f, -size.h * 0.5f, 0.0f, 1.0f};
    m_vecVertices.push_back({
        .position = {res.x * aspect, res.yzw},
        .color = colors[3]
    });
}

inline void GeometryBatch::DrawGradientRect(const vec2& size, const vec2& pos, float rotation, const std::array<vec4, 4>& colors, float depth)
{
    DrawGradientRect(size, {pos, depth}, {0.0f, 0.0f, rotation}, colors);
}

inline void GeometryBatch::DrawGradientTriangle(const vec3& pos0, const vec3& pos1, const vec3& pos2, const std::array<vec4, 3>& colors)
{
    assert(m_windowHandle);
    if(m_currDrawMode != GeoDrawMode::Triangle || m_vecVertices.size() + 3 >= g_kMaxGeoBatchVertices) this->Flush();
    m_currDrawMode = GeoDrawMode::Triangle;
    const vec2 scrSize = m_windowHandle->GetScreenSize();
    const mat4 pv = m_windowHandle->GetActiveFrustum(m_passMode).GetMatrix();
    const float aspect = (m_passMode == Pass::Pass3D ? 1.0f : scrSize.h / scrSize.w);
    m_vecVertices.push_back({
        .position = pv * vec4{pos0.x * aspect, pos0.yz, 1.0f},
        .color = colors[0]
    });
    m_vecVertices.push_back({
        .position = pv * vec4{pos1.x * aspect, pos1.yz, 1.0f},
        .color = colors[1]
    });
    m_vecVertices.push_back({
        .position = pv * vec4{pos2.x * aspect, pos2.yz, 1.0f},
        .color = colors[2]
    });
}

inline void GeometryBatch::DrawGradientTriangle(const vec2& pos0, const vec2& pos1, const vec2& pos2, const std::array<vec4, 3>& colors, float depth)
{
    DrawGradientTriangle({pos0, depth}, {pos1, depth}, {pos2, depth}, colors);
}

inline void GeometryBatch::DrawRectOutline(const vec2& pos, const vec2& size, const vec4& color, float width, float depth)
{
    DrawLine(
    {
        pos.x - size.w * 0.5f,
        pos.y - size.h * 0.5f
    }, 
    {
        pos.x + size.w * 0.5f,
        pos.y - size.h * 0.5f
    }, color, width, depth);
    DrawLine(
    {
        pos.x - size.w * 0.5f,
        pos.y + size.h * 0.5f
    }, 
    {
        pos.x + size.w * 0.5f,
        pos.y + size.h * 0.5f
    }, color, width, depth);
    DrawLine( 
    {
        pos.x + size.w * 0.5f,
        pos.y - size.h * 0.5f
    }, 
    {
        pos.x + size.w * 0.5f,
        pos.y + size.h * 0.5f
    }, color, width, depth);
    DrawLine( 
    {
        pos.x - size.w * 0.5f,
        pos.y - size.h * 0.5f
    }, 
    {
        pos.x - size.w * 0.5f,
        pos.y + size.h * 0.5f
    }, color, width, depth);
}

inline void GeometryBatch::DrawPolygon(const std::vector<vec3>& points, const std::vector<vec4>& colors)
{
    assert(points.size() == colors.size() && points.size() > 3);
    const std::size_t size = points.size();
    for(std::size_t i = 1; i < size; i++)
        DrawGradientTriangle(points[0], points[i], points[(i + 1) % size], {colors[0], colors[i], colors[(i + 1) % size]});
}

inline void GeometryBatch::DrawPolygon(const std::vector<vec2>& points, const std::vector<vec4>& colors, float depth)
{
    assert(points.size() == colors.size() && points.size() > 3);
    const std::size_t size = points.size();
    for(std::size_t i = 1; i < size; i++)
        DrawGradientTriangle(points[0], points[i], points[(i + 1) % size], {colors[0], colors[i], colors[(i + 1) % size]}, depth);
}

inline void GeometryBatch::DrawTriangleOutline(const vec2& pos0, const vec2& pos1, const vec2& pos2, const vec4& color, float width, float depth)
{
    DrawLine(pos0, pos1, color, width, depth);
    DrawLine(pos1, pos2, color, width, depth);
    DrawLine(pos2, pos0, color, width, depth);
}

inline void GeometryBatch::Flush()
{
    assert(m_windowHandle);
    glLineWidth(m_lineWidth);
    m_windowHandle->SetShader(2);
    const std::size_t size = m_vecVertices.size();
    g_kMapIndexGenFunc.at(m_currDrawMode)(size, m_vecIndices);
    m_vao.Bind();
    m_vbo.Map(m_vecVertices);
    m_ebo.Map(m_vecIndices);
    const std::int32_t mode = g_kMapRenderMode.at(m_currDrawMode);
    if(mode != -1) glDrawElements(mode, m_vecIndices.size(), GL_UNSIGNED_SHORT, 0);
    m_vao.Unbind();
    m_vecIndices.clear();
    m_vecVertices.clear();
}