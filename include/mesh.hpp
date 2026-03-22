#ifndef MESH_HPP
#define MESH_HPP

struct default_3d_vertex
{
    vec3 position = vec3::Zero();
    vec3 normal = vec3::Zero();
    vec2 texcoord = vec2::Zero();
    vec4 color = vec4::UnitW();
};

class Mesh
{
private:
    VAO m_vao;
    Buffer<default_3d_vertex, GL_ARRAY_BUFFER> m_vbo;
    Buffer<std::uint32_t, GL_ELEMENT_ARRAY_BUFFER> m_ebo;
    int m_drawMode = GL_TRIANGLES;
    bool m_useIndexBuffer = false;
    std::size_t m_numIndices = 0;
public:
    Transform<float, 3> transform;
    std::array<Material, g_kMaterialCount> materials;
public:
    template <typename ContTL, typename ContTR = std::vector<std::uint32_t>>
    void Build(const ContTL& vertices, const ContTR& indices = {},
        int flag = GL_STATIC_DRAW, std::enable_if_t<is_container_v<ContTL, ContTR> && 
            std::is_same_v<default_3d_vertex, inner_type_t<ContTL>> &&
            std::is_same_v<std::uint32_t, inner_type_t<ContTR>>>* = 0);
    template <typename ContTL, typename ContTR = std::vector<std::uint32_t>>
    void Map(const ContTL& vertices, const ContTR& indices = {},
        std::enable_if_t<is_container_v<ContTL, ContTR> &&
            std::is_same_v<default_3d_vertex, inner_type_t<ContTL>> &&
            std::is_same_v<std::uint32_t, inner_type_t<ContTR>>>* = 0);
public:
    void Draw(Window* windowHandle);
};

inline vec2 FromAssimpVector2(const aiVector2D& vec)
{
    return {vec.x, vec.y};
}

inline vec3 FromAssimpVector3(const aiVector3D& vec)
{
    return {vec.x, vec.y, vec.z};
}

inline mat4 FromAssimpMatrix4(const aiMatrix4x4& mat)
{
    mat4 res = mat4::Identity();
    res[0][0] = mat.a1; res[1][0] = mat.a2; res[2][0] = mat.a3; res[3][0] = mat.a4;
    res[0][1] = mat.b1; res[1][1] = mat.b2; res[2][1] = mat.b3; res[3][1] = mat.b4;
    res[0][2] = mat.c1; res[1][2] = mat.c2; res[2][2] = mat.c3; res[3][2] = mat.c4;
    res[0][3] = mat.d1; res[1][3] = mat.d2; res[2][3] = mat.d3; res[3][3] = mat.d4;
    return res;
}

inline quat FromAssimpQuaternion(const aiQuaternion& q)
{
    return {q.w, q.x, q.y, q.z};
}

template <typename ContT>
inline std::enable_if_t<is_container_v<ContT> && std::is_same_v<default_3d_vertex, inner_type_t<ContT>>, void> 
SubdivideFace(ContT& vertices, const vec3& pos0, const vec3& pos1, const vec3& pos2, int depth,
    std::void_t<decltype(std::declval<ContT>().push_back(default_3d_vertex()))>* = 0)
{
    if (depth == 0)
    {
        vertices.push_back({pos0});
        vertices.push_back({pos1});
        vertices.push_back({pos2});
        return;
    }
    const vec3 pos01 = (pos0 + pos1).Norm();
    const vec3 pos12 = (pos1 + pos2).Norm();
    const vec3 pos02 = (pos0 + pos2).Norm();
    SubdivideFace(vertices, pos0, pos01, pos02, depth-1);
    SubdivideFace(vertices, pos1, pos12, pos01, depth-1);
    SubdivideFace(vertices, pos2, pos02, pos12, depth-1);
    SubdivideFace(vertices, pos01, pos12, pos02, depth-1);
}

template <typename ContT>
inline void InvertNormals(
    ContT& vertices,
    std::enable_if_t<is_container_v<ContT> &&
        std::is_same_v<default_3d_vertex, inner_type_t<ContT>>>* = 0)
{
    for(default_3d_vertex& v : vertices)
        v.normal *= -1;
}

void BuildCube(Mesh& mesh, bool map = false);
void BuildCylinderCap(std::vector<default_3d_vertex>& vertices, std::vector<std::uint32_t>& indices, bool isTop, const std::size_t& offset, const std::size_t& tesselation);
void BuildCone(Mesh& mesh, const std::size_t& tesselation = 48, bool map = false);
void BuildCylinder(Mesh& mesh, const std::size_t& tesselation = 48, bool map = false);
void BuildIcosehadron(Mesh& mesh, int depth = 3, bool map = false);
void BuildCapsule(Mesh& mesh, float height = 1.0f, const std::size_t& tesselation = 18, bool map = false);
void BuildSphere(Mesh& mesh, const std::size_t& tesselation = 18, bool map = false);
void BuildModelFromFile(std::vector<Mesh>& model, const std::string& file);

#endif