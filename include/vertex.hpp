#ifndef VERTEX_HPP
#define VERTEX_HPP

struct VertexPosCol
{
    vec4 pos;
    vec4 col;
};

struct VertexPosNormTexCol
{
    vec3 pos;
    vec3 norm;
    vec2 tex;
    vec4 col;
};

struct VertexPosTexColIndex
{
    vec4 pos;
    vec2 tex;
    vec4 col;
    std::uint32_t index;
};

#endif