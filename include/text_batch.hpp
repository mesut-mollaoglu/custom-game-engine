#ifndef TEXT_BATCH_HPP
#define TEXT_BATCH_HPP

constexpr float g_kDefaultTextBatchCellWidth = 1.0f / (float)(g_kNumCharacters);

struct TextBatch
{
    SpriteBatch m_sprBatch;
    Decal m_defFontDecal;
    inline TextBatch() = default;
    TextBatch(Window* window);
    void DrawCharacter(
        const vec2& pos,
        char c,
        const vec2& scale = vec2::One(),
        const Flip& flip = Flip::None,
        float rotation = 0.0f,
        float depth = 0.0f,
        const vec4& color = vec4::One()
    );  
    void DrawText(
        const vec2& pos,
        const std::string& text,
        const vec2& scale = vec2::One(),
        const Flip& flip = Flip::None,
        float rotation = 0.0f,
        const vec4& color = vec4::One(),
        const vec2& origin = vec2::Zero(),
        float depth = 0.0f
    );
    void DrawText(
        const std::string& text,
        Transform<float, 2>& transform,
        const Flip& flip = Flip::None,
        const vec4& color = vec4::One(),
        const vec2& origin = vec2::Zero(),
        float depth = 0.0f
    );
    void Flush();
};

#endif