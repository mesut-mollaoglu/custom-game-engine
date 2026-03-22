#ifndef SPRITE_BATCH_HPP
#define SPRITE_BATCH_HPP

extern const std::array<vec4, 4> g_kDefaultCornerColors;
inline constexpr std::uint32_t g_kSpriteBatchMaxSprites = 32u;

struct sprite_batch_vertex
{
    vec4 position;
    vec2 texcoord;
    vec4 color;
    std::uint32_t texture;
};

enum class SprSortMode : std::uint8_t
{
    FrontToBack,
    BackToFront
};

struct SpriteBatch
{
    VAO m_vao;
    Window* m_windowHandle = nullptr;
    Buffer<sprite_batch_vertex, GL_ARRAY_BUFFER> m_vbo;
    Buffer<std::uint16_t, GL_ELEMENT_ARRAY_BUFFER> m_ebo;
    std::vector<sprite_batch_vertex> m_vecVertices;
    std::vector<std::uint16_t> m_vecIndices;
    std::vector<std::uint32_t> m_vecTextures;
    Pass m_passMode = Pass::Pass2D;
    SprSortMode m_sprSortMode = SprSortMode::BackToFront;
    inline SpriteBatch() = default;
    SpriteBatch(Window* m_windowHandle);
    void Draw(
        const Decal& dec,
        const vec2& pos,
        const vec2& scale = vec2::One(),
        float rotation = 0.0f,
        const Flip& flip = Flip::None,
        float depth = 0.0f,
        const std::array<vec4, 4>& colors = g_kDefaultCornerColors,
        const Rect<float>& src = {0.0f, 1.0f},
        const vec2& origin = {0.5f, 0.5f}
    );
    void Draw(
        const Decal& dec,
        Transform<float, 2>& transform,
        const Flip& flip = Flip::None,
        float depth = 0.0f,
        const std::array<vec4, 4>& colors = g_kDefaultCornerColors,
        const Rect<float>& src = {0.0f, 1.0f},
        const vec2& origin = {0.5f, 0.5f}
    );
    void Draw(
        const Decal& dec,
        Rect<float> dst,
        const Flip& flip = Flip::None,
        float depth = 0.0f,
        const std::array<vec4, 4>& colors = g_kDefaultCornerColors,
        const Rect<float>& src = {0.0f, 1.0f}
    );
    void Draw(
        const Decal& dec,
        const mat4& transform,
        const Flip& flip = Flip::None,
        const std::array<vec4, 4>& colors = g_kDefaultCornerColors,
        const Rect<float>& src = {0.0f, 1.0f},
        const vec2& origin = {0.5f, 0.5f}
    );
    void Draw(
        const Decal& dec,
        const std::array<vec3, 4>& points,
        const std::array<vec4, 4>& colors = g_kDefaultCornerColors,
        const Flip& flip = Flip::None,
        const Rect<float>& src = {0.0f, 1.0f}
    );
    void SortSprites();
    void Flush();
};

#endif